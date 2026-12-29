"""Collects runs/*.metrics.json in runs/run_record.json and checks the acceptance numbers.

    python3 scripts/run_record.py model_hash [--tests-passed]

The hash identifies the Dyad source that the runs came from. Pass --tests-passed only after every
test group passed on that source. Without it, an earlier pass counts only if the hash is the same.

Needs only the Python standard library. Run every case of scripts/save_runs.jl first.
"""
import datetime, json, pathlib, platform, re, sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
RUNS = ROOT / "runs"
ORDER = ["rated", "low_supply", "sag", "recovered", "generated_c", "supply_returns", "flux_error", "step", "step_twin", "sweep", "margins", "flux_error_180V", "winding_1_0", "winding_0_9", "winding_0_8"]
CHECKS = [
    ("rated", "steady_rate", ">=", 99.5), ("low_supply", "steady_rate", ">=", 99.5),
    ("sag", "steady_rate", ">=", 79.0), ("sag", "steady_rate", "<=", 85.0),
    ("recovered", "steady_rate", ">=", 98.0), ("flux_error", "steady_rate", ">=", 98.0),
    ("winding_0_8", "steady_rate", ">=", 99.5), ("winding_0_8", "steady_copper_loss", "<=", 45.0), ("winding_0_8", "peak_current", "<=", 40.0),
    ("sweep", "peak_current_190V", "<=", 40.0), ("sweep", "peak_current_160V_weakened", "<=", 40.0),
    ("generated_c", "largest_difference_from_blocks", "<=", 0.01),
    *[("margins", f"position_phase_margin_{v}V", ">=", 45.0) for v in (250, 270, 280)],
    *[("margins", f"position_gain_margin_{v}V", ">=", 6.0) for v in (250, 270, 280)],
    *[(r, "energy_error", "<=", 1e-4) for r in ORDER[:7]],
    *[(r, "peak_current", "<=", 40.0) for r in ORDER[:9]],
    *[(r, "max_voltage_command", "<=", 1 + 1e-6) for r in ORDER[:9]],
    *[(r, "max_motor_voltage", "<=", 1 + 1e-6) for r in ORDER[:9]],
]

HASH = sys.argv[1] if len(sys.argv) > 1 else ""
if not re.fullmatch("[0-9a-f]{64}", HASH):
    sys.exit("The first argument must be the model hash")
runs = [json.loads((RUNS / f"{name}.metrics.json").read_text()) for name in ORDER]
metrics = {r["id"]: r["metrics"] for r in runs}
old = json.loads((RUNS / "run_record.json").read_text()) if (RUNS / "run_record.json").exists() else {}
models = []
for r in runs:
    component = r.pop("component")
    r["model"] = component.split(".")[-1]
    r["csv"] = f"{r['id']}.csv"
    r["model_hash"] = HASH
    if component not in [m["component"] for m in models]:
        models.append({"id": r["model"], "component": component, "library": ".", "screenshots": []})
kernel = re.search(r'kernel = "(.*?)"', (ROOT / "Project.toml").read_text()).group(1)
tests = old.get("tests", {})
if "--tests-passed" in sys.argv:
    tests = {"passed": True, "groups": ["Generated", "Stroke", "Code", "Loops"], "log": "runs/tests.log", "model_hash": HASH}
elif tests.get("model_hash") != HASH:
    tests = {"passed": False, "note": "the model changed after the last test run"}
acceptance = []
for run, metric, op, limit in CHECKS:
    value = metrics[run][metric]["value"]
    met = value >= limit if op == ">=" else value <= limit
    acceptance.append({"run": run, "metric": metric, "op": op, "limit": limit, "value": value, "met": met})
    print("met    " if met else "NOT MET", run, metric, value, op, limit)
# The registered version of the motor library that Manifest.toml resolved to
library = re.search(r'\[\[deps\.ElectricDriveDemoComponents\]\](.*?)(?=\n\[\[|\Z)', (ROOT / "Manifest.toml").read_text(), re.S).group(1)
library = {k: re.search(rf'^{k} = "(.*?)"', library, re.M).group(1) for k in ("version", "git-tree-sha1")}
record = {"dyad_version": kernel, "library": {"name": "ElectricDriveDemoComponents", **library}, "platform": platform.system(), "date": datetime.date.today().isoformat(),
          "tests": tests, "acceptance": acceptance, "runs": runs, "models": models}
for m in models:
    before = next((o for o in old.get("models", []) if o["id"] == m["id"]), {})
    m.update({k: before.get(k, []) for k in ("screenshots", "live")})
(RUNS / "run_record.json").write_text(json.dumps(record, indent=1) + "\n")
print("Now run scripts/deck_data.py, which adds the data that only the deck needs")
