"""Splits the sag sweep into two curves for the deck. Run it after run_record.py.

Needs only the Python standard library.
"""
import csv, json, pathlib

RUNS = pathlib.Path(__file__).resolve().parent.parent / "runs"

record = json.loads((RUNS / "run_record.json").read_text())
runs = [r for r in record["runs"] if r["id"] not in ("sweep_off", "sweep_on")]
sweep = next(r for r in runs if r["id"] == "sweep")
rows = list(csv.DictReader((RUNS / "sweep.csv").open()))
for name, flag in (("sweep_off", "false"), ("sweep_on", "true")):
    part = sorted((r for r in rows if r["field_weakening"] == flag), key=lambda r: float(r["supply_V"]))
    with (RUNS / f"{name}.csv").open("w", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(["supply_V", "rate_mm_s", "peak_current_A"])
        w.writerows([r["supply_V"], r["rate_mm_s"], r["peak_current_A"]] for r in part)
    runs.append({"id": name, "csv": f"{name}.csv", "model": sweep["model"], "model_hash": sweep["model_hash"],
                 "inputs": {"field_weakening": flag == "true"}, "metrics": {}})
record["runs"] = runs
(RUNS / "run_record.json").write_text(json.dumps(record, indent=1, ensure_ascii=False) + "\n")
