#!/usr/bin/env python3

"""
Local testing tool for the interactive problem ito.

Disclaimer: This is NOT the code used by the real judge. It is a debugging aid:
it runs your program, plays the role of the hidden binary string, logs the
interaction and reports whether the position your program finally prints is
the correct one. It does not enforce time or memory limits.

Data file
---------
The tool is driven by a data file that holds exactly two integers

    n   the length of the hidden binary string, 2 <= n <= 100000;
    p   the position of the only '1' in it,      1 <= p <= n.

Whitespace and line breaks do not matter, so both ``8 3'' and

    8
    3

are accepted.

Interaction protocol (same as the statement)
--------------------------------------------
    tool    -> program:  n
    program -> tool:     m                    (one positive integer, 1 <= m <= n)
    program -> tool:     m lines "l_i r_i"    (1 <= l_i <= r_i <= n)
    tool    -> program:  a binary string of length m,
                         whose i-th character is 1 iff l_i <= p <= r_i
    program -> tool:     p'                   (1 <= p' <= n)

The tool checks only that p' equals the hidden p.

Usage
-----
    python ito_testing_tool.py [--quiet] <data_file> <program> [arguments...]

Examples:

    python ito_testing_tool.py 1.in ./myprogram
    python ito_testing_tool.py 1.in java -cp . MyProgram
    python ito_testing_tool.py 1.in python3 myprogram.py

The complete interaction is printed unless ``--quiet`` is given. The verdict
is written to stderr; the exit code is 0 if the answer is correct.
"""

from __future__ import annotations

import argparse
import subprocess
import sys
from collections import deque


class Failure(RuntimeError):
    """The tested program violated the interaction format."""


class Reader:
    """Reads whitespace-separated tokens from the tested program's stdout."""

    def __init__(self, stream, verbose: bool) -> None:
        self.stream = stream
        self.verbose = verbose
        self.tokens: deque[str] = deque()

    def _read_more(self) -> bool:
        line = self.stream.readline()
        if not line:
            return False
        if self.verbose:
            print("<", line.rstrip("\r\n"), flush=True)
        self.tokens.extend(line.split())
        return True

    def next_int(self, what: str, low: int, high: int) -> int:
        while not self.tokens:
            if not self._read_more():
                raise Failure(f"the program stopped producing output while reading {what}")
        token = self.tokens.popleft()
        try:
            value = int(token)
        except ValueError:
            raise Failure(f"expected an integer for {what}, got {token!r}")
        if not low <= value <= high:
            raise Failure(f"{what} = {value} is outside [{low}, {high}]")
        return value

    def expect_end(self) -> None:
        while True:
            if self.tokens:
                raise Failure(f"extra output after the answer: {self.tokens[0]!r}")
            if not self._read_more():
                return


def send(proc: subprocess.Popen, text: str, verbose: bool) -> None:
    if verbose:
        print(">", text, flush=True)
    try:
        proc.stdin.write(text + "\n")
        proc.stdin.flush()
    except (BrokenPipeError, OSError):
        raise Failure("the program closed its input unexpectedly")


def read_data(path: str) -> tuple[int, int]:
    try:
        with open(path, "r", encoding="utf-8") as f:
            tokens = f.read().split()
    except OSError as exc:
        raise Failure(f"cannot read the data file: {exc}")
    if len(tokens) != 2:
        raise Failure(f"the data file must contain exactly two integers (n and p), found {len(tokens)}")
    try:
        n, p = int(tokens[0]), int(tokens[1])
    except ValueError:
        raise Failure("the data file must contain integers")
    if not 2 <= n <= 100000:
        raise Failure(f"n = {n} is outside [2, 100000]")
    if not 1 <= p <= n:
        raise Failure(f"p = {p} is outside [1, {n}]")
    return n, p


def interact(program: list[str], n: int, p: int, verbose: bool) -> tuple[int, int, int]:
    """Run one interaction; returns (m, printed position, exit code)."""
    try:
        proc = subprocess.Popen(
            program,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            text=True,
            bufsize=1,
        )
    except OSError as exc:
        raise Failure(f"cannot start the program: {exc}")

    reader = Reader(proc.stdout, verbose)
    try:
        send(proc, str(n), verbose)
        m = reader.next_int("m", 1, n)
        intervals = []
        for i in range(1, m + 1):
            left = reader.next_int(f"l_{i}", 1, n)
            right = reader.next_int(f"r_{i}", 1, n)
            if left > right:
                raise Failure(f"interval {i} = [{left}, {right}] has l > r")
            intervals.append((left, right))

        answer = "".join("1" if left <= p <= right else "0" for left, right in intervals)
        send(proc, answer, verbose)

        guess = reader.next_int("the position p", 1, n)
        reader.expect_end()
    except BaseException:
        try:
            proc.kill()
        except OSError:
            pass
        proc.wait()
        raise

    try:
        proc.stdin.close()
    except (BrokenPipeError, OSError):
        pass
    try:
        code = proc.wait(timeout=10)
    except subprocess.TimeoutExpired:
        proc.kill()
        proc.wait()
        raise Failure("the program did not exit after printing the answer")
    return m, guess, code


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Local testing tool for the interactive problem ito.",
        usage="%(prog)s [--quiet] <data_file> <program> [arguments...]",
    )
    parser.add_argument("--quiet", "-q", action="store_true", help="do not print the interaction")
    parser.add_argument("data", help="data file containing two integers: n and p")
    parser.add_argument("program", nargs=argparse.REMAINDER, help="program to test, with its arguments")
    args = parser.parse_args()
    if not args.program:
        parser.error("must specify the program to test")

    verbose = not args.quiet
    try:
        n, p = read_data(args.data)
        if verbose:
            print(f"case: n = {n}, hidden position p = {p}", flush=True)
        m, guess, code = interact(args.program, n, p, verbose)
    except Failure as exc:
        print(f"Wrong answer: {exc}", file=sys.stderr)
        return 1

    if guess != p:
        print(f"Wrong answer: expected the position {p}, got {guess}.", file=sys.stderr)
        return 1

    print(f"Correct: n = {n}, hidden position p = {p}, intervals = {m}.", file=sys.stderr)
    if code != 0:
        print(f"note: the program exited with code {code}.", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
