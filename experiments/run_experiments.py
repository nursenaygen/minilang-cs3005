#!/usr/bin/env python3
"""Generates programs, measures them and writes raw data, tables and charts."""
import csv
import math
import pathlib
import platform
import statistics
import subprocess
import sys

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parent
SAMPLES = 10
CONDITIONS = [("A", 100), ("A", 1000), ("A", 10000),
              ("B", 1000), ("B", 10000), ("B", 100000)]
STAGES = ["lex_ms", "parse_ms", "exec_ms"]
FIELDS = ["tokens", "nodes", "steps"] + STAGES


def program(kind, size):
    """Returns the source text and the output it must print."""
    if kind == "A":
        return ("let x = 0;\n" + "x = x + 1;\n" * size + "print(x);\n",
                "%d\n" % size)
    return ("let i = 0;\nlet total = 0;\nwhile (i < %d) {\n"
            "    total = total + i;\n    i = i + 1;\n}\nprint(total);\n" % size,
            "%d\n" % (size * (size - 1) // 2))


def output(command):
    return subprocess.run(command, cwd=ROOT, check=True, capture_output=True,
                          text=True).stdout


def chart(path, title, x_label, sizes, series):
    """Log-log line chart written as plain SVG (no external library)."""
    values = [v for _, points in series for v in points]
    low = math.floor(math.log10(min(values)))
    high = math.ceil(math.log10(max(values)))
    x0, x1 = math.log10(sizes[0]), math.log10(sizes[-1])

    def px(size):
        return 90 + (math.log10(size) - x0) / (x1 - x0) * 480

    def py(value):
        return 330 - (math.log10(value) - low) / (high - low) * 280

    out = ['<svg xmlns="http://www.w3.org/2000/svg" width="640" height="400" '
           'font-family="sans-serif" font-size="12">',
           '<rect width="640" height="400" fill="white"/>',
           '<text x="320" y="24" text-anchor="middle" font-size="15">%s</text>'
           % title]
    for power in range(low, high + 1):
        y = py(10 ** power)
        out.append('<line x1="90" x2="570" y1="%.1f" y2="%.1f" stroke="#ddd"/>'
                   '<text x="82" y="%.1f" text-anchor="end">%g</text>'
                   % (y, y, y + 4, 10 ** power))
    for size in sizes:
        out.append('<text x="%.1f" y="350" text-anchor="middle">%d</text>'
                   % (px(size), size))
    out.append('<text x="330" y="375" text-anchor="middle">%s (log scale)'
               '</text>' % x_label)
    out.append('<text transform="translate(24,190) rotate(-90)" '
               'text-anchor="middle">median time, ms (log scale)</text>')
    colors = ["#1f77b4", "#d62728", "#2ca02c"]
    for i, (name, points) in enumerate(series):
        line = " ".join("%.1f,%.1f" % (px(s), py(v))
                        for s, v in zip(sizes, points))
        out.append('<polyline points="%s" fill="none" stroke="%s" '
                   'stroke-width="2"/>' % (line, colors[i]))
        out.append('<text x="%d" y="44" fill="%s">%s</text>'
                   % (110 + i * 120, colors[i], name))
    path.write_text("\n".join(out + ["</svg>"]) + "\n")


def main():
    output(["make"])
    sources = [str(p.relative_to(ROOT)) for p in (ROOT / "src").glob("*.c")
               if p.name != "main.c"]
    compile_command = (["cc", "-std=c11", "-Wall", "-Wextra", "-O2", "-o",
                        "experiments/bench", "experiments/bench.c"]
                       + sorted(sources) + ["-lm"])
    output(compile_command)

    folder = HERE / "programs"
    folder.mkdir(exist_ok=True)
    for kind, size in CONDITIONS:
        text, expected = program(kind, size)
        path = folder / ("%s_%d.ml" % (kind, size))
        path.write_text(text)
        if output(["./minilang", str(path)]) != expected:
            sys.exit("Wrong program output: " + path.name)

    rows = []
    for sample in range(1, SAMPLES + 1):
        print("sample %d of %d" % (sample, SAMPLES), flush=True)
        for kind, size in CONDITIONS:
            line = output(["experiments/bench",
                           "experiments/programs/%s_%d.ml" % (kind, size)])
            row = {"experiment": kind, "size": size, "sample": sample}
            row.update(zip(FIELDS, line.strip().split(",")))
            rows.append(row)

    with open(HERE / "raw_results.csv", "w", newline="") as file:
        writer = csv.DictWriter(file, ["experiment", "size", "sample"] + FIELDS)
        writer.writeheader()
        writer.writerows(rows)

    cpu = platform.processor()
    if platform.system() == "Darwin":
        cpu = output(["sysctl", "-n", "machdep.cpu.brand_string"]).strip()

    (HERE / "settings.txt").write_text(
        "CPU: %s\nSystem: %s\nMachine: %s\nCompiler: %s\nBuild: %s\nSamples: %d\n"
        % (cpu, platform.platform(), platform.machine(),
           output(["cc", "--version"]).splitlines()[0],
           " ".join(compile_command), SAMPLES))

    report = ["# Experiment summary (times in ms: median / stdev / min / max)",
              ""]
    medians = {}
    for kind in ("A", "B"):
        report += ["## Experiment " + kind, "",
                   "| Size | Tokens | AST nodes | Steps | Lexing | Parsing "
                   "| Execution |", "|---|---|---|---|---|---|---|"]
        for k, size in CONDITIONS:
            if k != kind:
                continue
            group = [r for r in rows
                     if r["experiment"] == k and r["size"] == size]
            cells = [str(size), group[0]["tokens"], group[0]["nodes"],
                     group[0]["steps"]]
            for stage in STAGES:
                data = [float(r[stage]) for r in group]
                medians[k, size, stage] = statistics.median(data)
                cells.append("%.5f / %.5f / %.5f / %.5f"
                             % (statistics.median(data), statistics.stdev(data),
                                min(data), max(data)))
            report.append("| " + " | ".join(cells) + " |")
        report.append("")
    summary = "\n".join(report)
    (HERE / "summary.md").write_text(summary + "\n")

    for kind, label, name in (("A", "assignment statements", "chart_a.svg"),
                              ("B", "loop iterations", "chart_b.svg")):
        sizes = [s for k, s in CONDITIONS if k == kind]
        chart(HERE / name, "Experiment " + kind, label, sizes,
              [(stage[:-3], [medians[kind, s, stage] for s in sizes])
               for stage in STAGES])
    print()
    print(summary)


if __name__ == "__main__":
    main()
