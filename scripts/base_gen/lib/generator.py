from pathlib import Path
from jinja2 import Environment, FileSystemLoader, Template
from . import model_loader
import shutil
import graphviz
import subprocess


def render_and_format(out_path: Path, template: Template, data: dict, formatter: str):
    out_path.write_text(template.render(data))

    if formatter:
        cmd = f"{formatter} {out_path.resolve()}"
        print(f"Running: {cmd}")
        subprocess.call(cmd, shell=True)


def generate(model_path: Path, out_dir: Path, formatter: str):
    model = model_loader.load_model(model_path)
    if out_dir.exists():
        shutil.rmtree(out_dir)

    out_dir.mkdir(parents=True, exist_ok=True)
    (out_dir / Path("inc")).mkdir(parents=True, exist_ok=True)
    (out_dir / Path("src")).mkdir(parents=True, exist_ok=True)

    env = Environment(
        loader=FileSystemLoader(Path(__file__).parent.parent / "templates"),
        trim_blocks=True,
        lstrip_blocks=True,
    )

    signals_hdr_tpl = env.get_template(f"signals.h.j2")
    signals_src_tpl = env.get_template(f"signals.c.j2")
    task_signals_hdr_tpl = env.get_template(f"task_signals.h.j2")
    task_signals_src_tpl = env.get_template(f"task_signals.c.j2")
    interrupt_signals_hdr_tpl = env.get_template(f"interrupt_signals.h.j2")
    interrupt_signals_src_tpl = env.get_template(f"interrupt_signals.c.j2")

    tasks_hdr_tpl = env.get_template(f"tasks.h.j2")
    tasks_src_tpl = env.get_template(f"tasks.c.j2")

    render_and_format(
        out_dir / Path("inc") / Path("freertosgen_signals.h"),
        signals_hdr_tpl,
        {"model": model},
        formatter,
    )

    render_and_format(
        out_dir / Path("src") / Path("freertosgen_signals.c"),
        signals_src_tpl,
        {"model": model},
        formatter,
    )

    render_and_format(
        out_dir / Path("inc") / Path("freertosgen_tasks.h"),
        tasks_hdr_tpl,
        {"tasks": model.tasks},
        formatter,
    )
    render_and_format(
        out_dir / Path("src") / Path("freertosgen_tasks.c"),
        tasks_src_tpl,
        {"tasks": model.tasks},
        formatter,
    )

    for task in model.tasks:
        writeable_signals = [
            model.signals[s] for s in task.writes if s in model.signals
        ]
        readable_signals = [model.signals[s] for s in task.reads if s in model.signals]

        render_and_format(
            out_dir / Path("inc") / Path(f"{task.name}_signals.h"),
            task_signals_hdr_tpl,
            {
                "model": model,
                "task": task,
                "writeable_signals": writeable_signals,
                "readable_signals": readable_signals,
            },
            formatter,
        )
        render_and_format(
            out_dir / Path("src") / Path(f"{task.name}_signals.c"),
            task_signals_src_tpl,
            {
                "model": model,
                "task": task,
                "writeable_signals": writeable_signals,
                "readable_signals": readable_signals,
            },
            formatter,
        )

    for interrupt in model.interrupts:
        writeable_signals = [
            model.signals[s] for s in interrupt.writes if s in model.signals
        ]
        readable_signals = [
            model.signals[s] for s in interrupt.reads if s in model.signals
        ]

        render_and_format(
            out_dir / Path("inc") / Path(f"{interrupt.name}_signals.h"),
            interrupt_signals_hdr_tpl,
            {
                "model": model,
                "interrupt": interrupt,
                "writeable_signals": writeable_signals,
                "readable_signals": readable_signals,
            },
            formatter,
        )
        render_and_format(
            out_dir / Path("src") / Path(f"{interrupt.name}_signals.c"),
            interrupt_signals_src_tpl,
            {
                "model": model,
                "interrupt": interrupt,
                "writeable_signals": writeable_signals,
                "readable_signals": readable_signals,
            },
            formatter,
        )


def generate_signal_graph(model_path: Path, out_path: Path):
    fmt = out_path.suffix[1:]
    model = model_loader.load_model(model_path)

    g = graphviz.Digraph("G", filename="cluster.gv", edge_attr={"dir": "forward"})
    g.attr(rankdir="LR")

    signals = list(model.signals.keys())
    tasks = [task.name for task in model.tasks]
    interrupts = [intr.name for intr in model.interrupts]

    with g.subgraph(name="cluster_0") as c:
        for task in tasks:
            c.node(f"{task}_writer", label=task, shape="rectangle")
        for intr in interrupts:
            c.node(f"{intr}_writer", label=intr, shape="rectangle", style="rounded")

    with g.subgraph(name="cluster_1") as c:
        for signal in signals:
            c.node(signal, label=signal, shape="rectangle")

    with g.subgraph(name="cluster_2") as c:
        for task in tasks:
            c.node(f"{task}_reader", label=task, shape="rectangle")
        for intr in interrupts:
            c.node(f"{intr}_reader", label=intr, shape="rectangle", style="rounded")

    for task in model.tasks:
        for write_signal in task.writes:
            g.edge(f"{task.name}_writer", write_signal)
        for read_signal in task.reads:
            g.edge(read_signal, f"{task.name}_reader")

    for intr in model.interrupts:
        for write_signal in intr.writes:
            g.edge(f"{intr.name}_writer", write_signal)
        for read_signal in intr.reads:
            g.edge(read_signal, f"{intr.name}_reader")

    out_path.parent.mkdir(parents=True, exist_ok=True)
    g.render(filename=out_path.parent / out_path.stem, format=fmt, cleanup=True)
