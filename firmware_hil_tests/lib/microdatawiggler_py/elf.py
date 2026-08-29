"""Resolve firmware variables (address + C type) from an ELF's DWARF info.

pyocd finds a symbol's address and size in the ELF symbol table but never
decodes the C type, so it cannot tell a float from a uint32. Only file-scope
variables resolve: those are the DW_TAG_variable DIEs directly under a
compilation unit that carry a constant DW_OP_addr location. Locals live on the
stack and have no fixed address.

Requires a Debug build - optimization strips those location expressions.
"""
import struct
from dataclasses import dataclass

from elftools.elf.elffile import ELFFile

_DW_OP_ADDR = 0x03

_LOCATION_FORMS = (
    "DW_FORM_exprloc", "DW_FORM_block",
    "DW_FORM_block1", "DW_FORM_block2", "DW_FORM_block4",
)

# Matched on the typedef itself, so the reported type stays the name the
# firmware wrote ("uint8_t") rather than the "unsigned char" it expands to.
_TYPEDEF_TO_DTYPE = {
    "int8_t": "int8",   "uint8_t": "uint8",   "int16_t": "int16", "uint16_t": "uint16",
    "int32_t": "int32", "uint32_t": "uint32", "int64_t": "int64", "uint64_t": "uint64",
    "bool": "bool",     "_Bool": "bool",
}

# The spellings arm-none-eabi-gcc actually emits - it writes "short unsigned
# int", not "unsigned short int", so only these forms are worth carrying.
_BASE_TO_DTYPE = {
    "_Bool": "bool",          "float": "float",                  "double": "double",
    "char": "int8",           "signed char": "int8",             "unsigned char": "uint8",
    "short int": "int16",     "short unsigned int": "uint16",
    "int": "int32",           "unsigned int": "uint32",
    "long int": "int32",      "long unsigned int": "uint32",
    "long long int": "int64", "long long unsigned int": "uint64",
}

_ENUM_DTYPE = {1: "uint8", 2: "uint16", 4: "uint32", 8: "uint64"}


@dataclass(frozen=True)
class Symbol:
    name: str
    type: str    # human-readable C type, e.g. "volatile uint8_t" or "float [3]"
    dtype: str   # element dtype for pack/unpack, e.g. "uint8"
    address: int
    size: int    # total bytes
    count: int   # 1 for scalars, N for arrays


class ElfSymbolResolver:
    """Looks up file-scope variables by name in an ELF's DWARF debug info."""

    def __init__(self, elf_path):
        self.elf_path = str(elf_path)
        self._symbols: dict[str, Symbol] = {}

        with open(self.elf_path, "rb") as f:
            elf = ELFFile(f)
            if not elf.has_dwarf_info():
                raise RuntimeError(f"{self.elf_path} has no DWARF debug info - Debug build?")
            for cu in elf.get_dwarf_info().iter_CUs():
                self._parse_cu(cu.get_top_DIE(), cu["address_size"])

        if not self._symbols:
            raise RuntimeError(
                f"{self.elf_path} exposes no resolvable variables - optimization strips the "
                "DW_OP_addr locations this needs; point at a Debug build."
            )

    def names(self) -> list[str]:
        """Every variable this ELF exposes, sorted."""
        return sorted(self._symbols)

    def resolve(self, name: str) -> Symbol:
        try:
            return self._symbols[name]
        except KeyError:
            raise KeyError(
                f"Variable {name!r} not found in {self.elf_path} - it must be a file-scope "
                "variable in a Debug build."
            ) from None

    def _parse_cu(self, top_die, addr_size: int) -> None:
        for die in top_die.iter_children():
            if die.tag == "DW_TAG_variable" and "DW_AT_name" in die.attributes:
                symbol = self._make_symbol(die, addr_size)
                if symbol is not None:
                    # A file-level static can appear in several CUs describing
                    # the same storage; first wins.
                    self._symbols.setdefault(symbol.name, symbol)

    def _make_symbol(self, die, addr_size: int) -> Symbol | None:
        if "DW_AT_location" not in die.attributes or "DW_AT_type" not in die.attributes:
            return None  # extern declaration, or no storage of its own

        address = _parse_location(die.attributes["DW_AT_location"], addr_size)
        if not address:
            # None: not at a fixed address. 0: debug info left over for a
            # variable that didn't survive the link (--gc-sections).
            return None

        try:
            info = self._resolve_type(die.get_DIE_from_attribute("DW_AT_type"), [])
        except Exception:
            return None  # a missing or unsupported link in the type chain
        if info["dtype"] == "raw":
            return None  # struct/pointer/union: no scalar representation

        qualifiers = " ".join(info["qualifiers"])
        return Symbol(
            name=die.attributes["DW_AT_name"].value.decode(),
            type=f"{qualifiers} {info['type_name']}".strip(),
            dtype=info["dtype"],
            address=address,
            size=info["size"],
            count=info["count"],
        )

    def _resolve_type(self, die, qualifiers: list[str]) -> dict:
        """Walk a type chain down to a base type, collecting qualifiers.

        Anything with no scalar representation comes back with dtype "raw". A
        missing link raises, and _make_symbol treats that as unresolvable.
        """
        if die.tag == "DW_TAG_volatile_type":
            return self._resolve_type(die.get_DIE_from_attribute("DW_AT_type"),
                                      qualifiers + ["volatile"])

        if die.tag == "DW_TAG_const_type":
            return self._resolve_type(die.get_DIE_from_attribute("DW_AT_type"),
                                      qualifiers + ["const"])

        if die.tag == "DW_TAG_typedef":
            name = die.attributes["DW_AT_name"].value.decode()
            resolved = self._resolve_type(die.get_DIE_from_attribute("DW_AT_type"), [])
            return {**resolved, "qualifiers": qualifiers, "type_name": name,
                    "dtype": _TYPEDEF_TO_DTYPE.get(name, resolved["dtype"])}

        if die.tag == "DW_TAG_base_type":
            name = die.attributes["DW_AT_name"].value.decode()
            return {"qualifiers": qualifiers, "type_name": name,
                    "dtype": _BASE_TO_DTYPE.get(name, "raw"),
                    "size": die.attributes["DW_AT_byte_size"].value, "count": 1}

        if die.tag == "DW_TAG_enumeration_type":
            size = die.attributes["DW_AT_byte_size"].value
            return {"qualifiers": qualifiers, "type_name": "enum",
                    "dtype": _ENUM_DTYPE.get(size, "raw"), "size": size, "count": 1}

        if die.tag == "DW_TAG_array_type":
            element = self._resolve_type(die.get_DIE_from_attribute("DW_AT_type"), [])
            count = _array_count(die)
            size = (die.attributes["DW_AT_byte_size"].value
                    if "DW_AT_byte_size" in die.attributes else element["size"] * count)
            return {"qualifiers": qualifiers, "type_name": f"{element['type_name']} [{count}]",
                    "dtype": element["dtype"], "size": size, "count": count}

        return {"qualifiers": qualifiers, "type_name": "unknown",
                "dtype": "raw", "size": 0, "count": 1}


def _parse_location(loc_attr, addr_size: int) -> int | None:
    """The address out of a `DW_OP_addr <addr>` location expression."""
    if loc_attr.form not in _LOCATION_FORMS:
        return None  # a location list: the variable moves around
    expr = bytes(loc_attr.value)
    if len(expr) < 1 + addr_size or expr[0] != _DW_OP_ADDR:
        return None
    return struct.unpack("<I" if addr_size == 4 else "<Q", expr[1:1 + addr_size])[0]


def _array_count(die) -> int:
    for child in die.iter_children():
        if child.tag != "DW_TAG_subrange_type":
            continue
        if "DW_AT_count" in child.attributes:
            return child.attributes["DW_AT_count"].value
        if "DW_AT_upper_bound" in child.attributes:
            return child.attributes["DW_AT_upper_bound"].value + 1
        break
    return 1
