from dataclasses import dataclass, field
from typing import List, Dict
import yaml


@dataclass(frozen=True)
class Signal:
    name: str
    type: str


@dataclass(frozen=True)
class Task:
    name: str
    priority: int
    stack: int
    reads: List[str] = field(default_factory=list)
    writes: List[str] = field(default_factory=list)


@dataclass(frozen=True)
class Interrupt:
    name: str
    reads: List[str] = field(default_factory=list)
    writes: List[str] = field(default_factory=list)


@dataclass(frozen=True)
class Header:
    name: str


@dataclass(frozen=True)
class Model:
    signals: Dict[str, Signal]
    tasks: List[Task]
    interrupts: List[Interrupt]
    signal_type_headers: List[Header]


def load_model(path):
    data = yaml.safe_load(path.read_text())

    signals = {s["name"]: Signal(**s) for s in data.get("signals", [])}
    signal_type_headers = [Header(name=s) for s in data.get("signal_type_headers", [])]

    interrupts = []
    for i in data.get("interrupts", []):
        interrupts.append(
            Interrupt(
                name=i["name"],
                reads=i.get("reads", []),
                writes=i.get("writes", []),
            )
        )

    stack_type_t_bits = data.get("platform", {}).get("stack_type_t_bits", 32)
    get_platform_stack_size = lambda stack: stack // (stack_type_t_bits // 8)

    tasks = []
    for t in data.get("tasks", []):
        tasks.append(
            Task(
                name=t["name"],
                priority=t["priority"],
                stack=get_platform_stack_size(t["stack"]),
                reads=t.get("reads", []),
                writes=t.get("writes", []),
            )
        )

    return Model(
        signals=signals,
        tasks=tasks,
        interrupts=interrupts,
        signal_type_headers=signal_type_headers,
    )
