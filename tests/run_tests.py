#!/usr/bin/env python3
"""Runs every tests/*_cases.py file and the examples that have a .out file."""
import pathlib
import runpy
import subprocess
import sys
import tempfile

ROOT = pathlib.Path(__file__).resolve().parent.parent
BINARY = ROOT / "minilang"


def run(args, cwd):
    try:
        done = subprocess.run([str(BINARY)] + args, cwd=cwd, timeout=10,
                              capture_output=True, text=True)
    except subprocess.TimeoutExpired:
        return "timeout", "", ""
    return done.returncode, done.stdout, done.stderr


def load_cases():
    cases = []
    for path in sorted((ROOT / "tests").glob("*_cases.py")):
        cases += runpy.run_path(str(path))["CASES"]
    return cases


def main():
    if not BINARY.exists():
        sys.exit("Build the interpreter first: make")

    results = []
    with tempfile.TemporaryDirectory() as folder:
        for case in load_cases():
            ident, group, purpose, program, options, status, out, err = case
            if program is not None:  # None means: the file does not exist
                pathlib.Path(folder, ident + ".ml").write_text(program)
            code, stdout, stderr = run(options + [ident + ".ml"], folder)
            passed = (code == status and stdout == out and err in stderr
                      and (err != "" or stderr == ""))
            results.append((ident, group, purpose, program,
                            (status, out, err), (code, stdout, stderr), passed))

    for source in sorted((ROOT / "examples").glob("*.ml")):
        expected = source.with_suffix(".out")
        if not expected.exists():
            continue
        out = expected.read_text()
        code, stdout, stderr = run([source.name], source.parent)
        passed = code == 0 and stdout == out and stderr == ""
        results.append((source.stem, "example", "demonstration program",
                        source.read_text(), (0, out, ""),
                        (code, stdout, stderr), passed))

    report = ["# Test results", ""]
    groups = {}
    for ident, group, purpose, program, expected, actual, passed in results:
        verdict = "PASS" if passed else "FAIL"
        total = groups.setdefault(group, [0, 0])
        total[0] += passed
        total[1] += 1
        print(verdict, ident, "-", purpose)
        shown = "(missing file)" if program is None else program
        if len(shown) > 400:
            shown = shown[:400] + " ... (%d characters)" % len(shown)
        report += ["## %s: %s (%s)" % (ident, purpose, verdict), "",
                   "Input:", "", "~~~", shown, "~~~", "",
                   "Expected (status, stdout, error): `%r`" % (expected,), "",
                   "Actual (status, stdout, stderr): `%r`" % (actual,), ""]

    summary = ["| Group | Passed | Total |", "|---|---|---|"]
    summary += ["| %s | %d | %d |" % (g, p, t) for g, (p, t) in groups.items()]
    report[2:2] = summary + [""]
    (ROOT / "tests" / "results.md").write_text("\n".join(report) + "\n")

    failed = sum(not r[-1] for r in results)
    print("\n%d tests, %d failed" % (len(results), failed))
    sys.exit(1 if failed or not results else 0)


if __name__ == "__main__":
    main()
