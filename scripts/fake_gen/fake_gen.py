import argparse
import logging
import pathlib
import subprocess
import pycparser_fake_libc

SCRIPT_DIR = pathlib.Path(__file__).parent
FAKES_DIR = (SCRIPT_DIR / pathlib.Path("../../firmware_unit_tests/fakes")).resolve()


def main(args):
    fake_name = args.input_header.stem + "_fake.h"

    assert (
        args.input_header.parents[0].name == "inc"
    ), f"{args.input_header} parent directory was not 'inc'"

    fake_path = FAKES_DIR / pathlib.Path(args.input_header.parents[1].name) / fake_name
    fake_path.parent.mkdir(parents=True, exist_ok=True)

    cmd = [
        "python",
        "-m",
        "autofff",
        "-F",
        str(pycparser_fake_libc.directory),
        "-O",
        str(fake_path.resolve()),
        str(args.input_header.resolve()),
    ]

    logging.debug(f"Running: {cmd}")
    logging.info(f"Writing fake to {fake_path}")
    subprocess.run(cmd, check=True)

    cmd = [
        "clang-format",
        "-i",
        str(fake_path.resolve()),
    ]

    logging.debug(f"Running: {cmd}")
    logging.info(f"Formatting {fake_path}")
    subprocess.run(cmd, check=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument(
        "input_header",
        type=pathlib.Path,
        help=".h file to create the fake from",
    )

    logging.basicConfig(level=logging.INFO)

    main(parser.parse_args())
