import argparse
from pathlib import Path
import lib.generator


def main():
    parser = argparse.ArgumentParser(
        description="Code generator for FreeRTOS application base",
    )

    subparsers = parser.add_subparsers(dest="cmd")

    gen_p = subparsers.add_parser("generate", help="Generate freeRTOS base code")
    gen_p.add_argument(
        "-m", "--model", required=True, type=Path, help="YAML model file"
    )
    gen_p.add_argument("-o", "--out", required=True, type=Path, help="Output directory")
    gen_p.add_argument(
        "--formatter",
        type=str,
        help="Code formatter command to use (for example clang-format)",
    )

    graph_p = subparsers.add_parser("graph", help="Produce a signal flow graph")
    graph_p.add_argument(
        "-m", "--model", required=True, type=Path, help="YAML model file"
    )
    graph_p.add_argument(
        "-o", "--out", required=True, type=Path, help="Output image path (e.g. out.png)"
    )

    args = parser.parse_args()

    if args.cmd == "generate":
        lib.generator.generate(args.model, args.out, args.formatter)
    elif args.cmd == "graph":
        lib.generator.generate_signal_graph(args.model, args.out)


if __name__ == "__main__":
    main()
