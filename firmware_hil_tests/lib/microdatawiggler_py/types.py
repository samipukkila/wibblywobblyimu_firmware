"""Scalar packing shared by the ELF resolver and the client.

`dtype` strings are the wire between the two: the resolver derives one from the
variable's DWARF type, and the client packs/unpacks the bytes it moves with it.
Little-endian throughout, as every Cortex-M in practice is.
"""
import struct

_FORMATS = {
    "int8": "<b",   "uint8": "<B",   "int16": "<h",  "uint16": "<H",
    "int32": "<i",  "uint32": "<I",  "int64": "<q",  "uint64": "<Q",
    "float": "<f",  "double": "<d",  "bool": "<B",
}


def _format(dtype: str) -> str:
    try:
        return _FORMATS[dtype]
    except KeyError:
        raise ValueError(f"Unknown dtype {dtype!r}. Valid: {sorted(_FORMATS)}") from None


def pack(dtype: str, value) -> bytes:
    return struct.pack(_format(dtype), bool(value) if dtype == "bool" else value)


def unpack(dtype: str, data: bytes):
    fmt = _format(dtype)
    size = struct.calcsize(fmt)
    if len(data) != size:
        raise ValueError(f"Expected {size} bytes for {dtype!r}, got {len(data)}")
    (value,) = struct.unpack(fmt, data)
    return bool(value) if dtype == "bool" else value


def unpack_array(dtype: str, data: bytes, count: int) -> list:
    size = struct.calcsize(_format(dtype))
    if len(data) < size * count:
        raise ValueError(f"Expected {size * count} bytes for {count}x{dtype}, got {len(data)}")
    return [unpack(dtype, data[i * size:(i + 1) * size]) for i in range(count)]
