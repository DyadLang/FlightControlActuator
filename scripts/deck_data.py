"""Adds the data that only the deck needs to runs/run_record.json. Run it after run_record.py.

It splits the sag sweep into two curves, and calculates the rate limit without Dyad from the d/q
equations. The calculation shares the equations with the model, so it checks the implementation.
Needs only the Python standard library.
"""
import csv, json, math, pathlib

RUNS = pathlib.Path(__file__).resolve().parent.parent / "runs"
p, Rs, Ls, psi, m_max = 4, 0.2, 0.5e-3, 0.052, 0.95
F, lead, ratio, tau_friction = 20e3, 0.005, 5, 1.8


def rate_limit(V):
    "Steady ram rate in mm/s at which the motor needs all of the voltage, with no d-axis current."
    i_q = (F * lead / (2 * math.pi) + tau_friction) / ratio / (1.5 * p * psi)
    low, high = 0.0, 2000.0
    for _ in range(60):
        w = (low + high) / 2
        v = math.hypot(p * w * Ls * i_q, Rs * i_q + p * w * psi)
        low, high = (w, high) if v < m_max * V / math.sqrt(3) else (low, w)
    return 1000 * w / ratio * lead / (2 * math.pi)


record = json.loads((RUNS / "run_record.json").read_text())
runs = [r for r in record["runs"] if r["id"] not in ("sweep_off", "sweep_on", "hand_calculation")]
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
off = sorted((float(r["supply_V"]), float(r["rate_mm_s"])) for r in rows if r["field_weakening"] == "false")
(RUNS / "hand_calculation.csv").write_text("supply_V,rate_mm_s\n" + "".join(f"{V},{rate_limit(V):.4f}\n" for V, _ in off))
worst = max(abs(rate_limit(V) - rate) for V, rate in off)
runs.append({"id": "hand_calculation", "csv": "hand_calculation.csv", "kind": "reference", "inputs": {},
             "metrics": {"largest_difference": {"value": worst, "unit": "mm/s"}, "rate_200V": {"value": rate_limit(200), "unit": "mm/s"}}})
record["runs"] = runs
(RUNS / "run_record.json").write_text(json.dumps(record, indent=1, ensure_ascii=False) + "\n")
print("Largest difference from the hand calculation:", round(worst, 4), "mm/s")
