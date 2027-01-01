"""Collects runs/*.metrics.json in runs/run_record.json and checks the acceptance numbers.

    python3 scripts/run_record.py model_hash [--tests-passed]

The hash identifies the Dyad source that the runs came from. Pass --tests-passed only after every
test group passed on that source. Without it, an earlier pass counts only if the hash is the same.

It also writes the curves that combine several runs: the size of the damping branch and the measured
oscillation. Needs only the Python standard library. Run every group of scripts/save_runs.jl first.
"""
import csv, datetime, json, math, pathlib, platform, re, sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
RUNS = ROOT / "runs"
SIZES = [25, 40, 50, 75, 100, 125, 150, 200]
KINDS = ["accel", "accel2L", "sag2L", "unfiltered2L"]
RESISTANCES = [1.0, 1.5, 2.0, 3.0]
STROKES = ["published", "damped", "damped_2L", "sag_no_weakening", "sag", "sag_2L", "sag_2L_low_C", "sag_2L_50uF", "sag_at_60ms", "sag_at_100ms", "sag_at_600ms", "sag_at_690ms",
           "one_speed_at_100ms", "sag_280V_at_100ms", "sag_280V_at_690ms", "sag_250V_at_100ms", "sag_250V_at_690ms", "fast_sag_at_690ms",
           "flux_1_percent_high", "flux_2_percent_high", "flux_high_at_100ms", "flux_low_at_100ms", "flux_low_at_690ms",
           "sag_2L_low_C_unfiltered", "cause_270V", "cause_unfiltered", "cause_no_weakening", "cause_filtered", "cause_slow_filter", "sag_published", "sag_3_pole_pairs", "sag_4_pole_pairs", "sag_6_pole_pairs", "worst_3_pole_pairs", "worst_4_pole_pairs",
           "worst_6_pole_pairs", "unfiltered_4_pole_pairs", "fast_filter_4_pole_pairs", "generated_c"]
OTHERS = ["published_250", "published_2L", "slow_loop", "slow_loop_2L", "series_resistor", "series_resistor_2L", "voltage_filter",
          "voltage_filter_2L", "voltage_filter_sag", "voltage_filter_fast", "voltage_filter_fast_sag", "damped_250", "damped_280", "damped_low_C", "published_bus", "series_resistor_bus",
          "damped_bus", "published_resistive_bus", "simulation", "simulation_fix", "rig", "rig_1000uF"]
# The rate is 95 % of the published limit of 57.66 mm/s
LINK, RATE = 6.0, 0.95 * 57.66     # V, mm/s
# A transient of the link may last 10 ms and reach 60 V from the bus. In MIL-STD-704F, a normal transient may hold
# the bus at 200 V for 10 ms, and it may reach 330 V, which is 60 V above nominal
SHORT, PEAK = 10.0, 60.0     # ms, V
# The current reference is limited to 22.29 A. Our choice: the current may pass it by 10 %
CURRENT = 22.29 * 1.1     # A
TIMES = ["sag_at_60ms", "sag_at_100ms", "sag_at_600ms", "sag_at_690ms", "sag_280V_at_100ms", "sag_280V_at_690ms", "sag_250V_at_100ms", "sag_250V_at_690ms"]
FLUX = ["flux_1_percent_high", "flux_2_percent_high", "flux_high_at_100ms", "flux_low_at_100ms", "flux_low_at_690ms"]
POLES = ["worst_4_pole_pairs", "worst_6_pole_pairs"]
SAGS = ["sag", "sag_2L", "sag_2L_low_C", "generated_c", *TIMES]
STEADY = ["damped", "damped_2L", "sag", "sag_2L", "sag_2L_low_C", "generated_c"]
CHECKS = {
    "the recommended design meets the requirement": [
        *[(r, "accel_deviation", "<=", LINK) for r in STEADY + ["damped_250", "damped_280", "damped_low_C", "damped_bus"]],
        *[(r, "late_deviation", "<=", LINK) for r in STEADY + POLES],
        *[(r, k, "<=", v) for r in ["damped", "damped_2L", *SAGS, *POLES, *FLUX] for k, v in (("longest_outside", SHORT), ("stroke_deviation", PEAK))],
        *[(r, "lowest_rate", ">=", RATE) for r in ["damped", "damped_2L", *SAGS, "worst_6_pole_pairs", "flux_1_percent_high", "flux_low_at_100ms", "flux_low_at_690ms"]],
        *[(r, "peak_current", "<=", CURRENT) for r in ["damped", "damped_2L", *SAGS, *POLES, *FLUX]],
    ],
    "the other designs don't meet it": [
        *[(r, "longest_outside", ">", SHORT) for r in ("published", "published_2L", "slow_loop_2L", "series_resistor", "series_resistor_2L")],
        ("voltage_filter_sag", "stroke_deviation", ">", PEAK), *[(r, "lowest_rate", "<", RATE) for r in ("voltage_filter_sag", "voltage_filter_fast_sag")],
        ("sag_no_weakening", "lowest_rate", "<", RATE),
    ],
    "the cause of the second oscillation": [
        # The filter of the example is stable in the whole stroke at 270 V
        ("cause_270V", "late_deviation", "<=", LINK), ("cause_270V", "longest_outside", "<=", SHORT), ("cause_270V", "stroke_deviation", "<=", PEAK),
        # The oscillation needs field weakening, and the voltage filter removes it
        ("cause_unfiltered", "longest_outside", ">", SHORT), ("cause_no_weakening", "longest_outside", "<=", SHORT), ("cause_filtered", "longest_outside", "<=", SHORT),
        # A filter with one speed is too slow, or too fast for four pole pairs
        ("cause_slow_filter", "lowest_rate", "<", RATE), ("one_speed_at_100ms", "lowest_rate", "<", RATE), ("fast_filter_4_pole_pairs", "longest_outside", ">", SHORT),
        # Without the voltage filter, neither low capacitors nor 150 µF with four pole pairs are stable
        ("sag_2L_low_C_unfiltered", "longest_outside", ">", SHORT), ("unfiltered_4_pole_pairs", "longest_outside", ">", SHORT),
    ],
    "a smaller branch also meets the requirement, but not the stricter rule for its size": [
        ("sag_2L_50uF", "longest_outside", "<=", SHORT), ("sag_2L_50uF", "stroke_deviation", "<=", PEAK), ("sag_2L_50uF", "lowest_rate", ">=", RATE),
        ("sag_2L_50uF", "accel_deviation", ">", LINK),
    ],
    "the known limits": [("flux_2_percent_high", "lowest_rate", "<", RATE), ("flux_high_at_100ms", "lowest_rate", "<", RATE), ("fast_sag_at_690ms", "lowest_rate", "<", RATE),
                         ("worst_3_pole_pairs", "longest_outside", ">", SHORT), ("sag_3_pole_pairs", "lowest_rate", "<", RATE), ("sag_4_pole_pairs", "lowest_rate", "<", RATE)],
    "the published data and the energy balance": [
        ("simulation", "lowest_link", ">=", 130), ("simulation", "lowest_link", "<=", 160),
        ("simulation", "highest_link", ">=", 370), ("simulation", "highest_link", "<=", 400),
        ("rig", "frequency_error", "<=", 12), ("rig", "growth", ">", 0), ("rig_1000uF", "growth", "<", 0),
        ("generated_c", "largest_difference_from_blocks", "<=", 0.01), *[(r, "energy_error", "<=", 0.01) for r in STROKES],
    ],
}
OPS = {"<=": lambda a, b: a <= b, ">=": lambda a, b: a >= b, "<": lambda a, b: a < b, ">": lambda a, b: a > b}


def read(name):
    return json.loads((RUNS / f"{name}.metrics.json").read_text())


def write_csv(name, header, rows):
    with (RUNS / f"{name}.csv").open("w", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(header)
        w.writerows(rows)


def oscillation(times, values):
    """Return the time and half the height of each swing, the frequency and the growth rate."""
    swings = [((a + b) / 2, abs(y - x) / 2) for a, b, x, y in zip(times, times[1:], values, values[1:])]
    frequency = (len(times) - 1) / 2 / (times[-1] - times[0])
    t, z = [s[0] for s in swings], [math.log(s[1]) for s in swings]
    mt, mz = sum(t) / len(t), sum(z) / len(z)
    return swings, frequency, sum((a - mt) * (b - mz) for a, b in zip(t, z)) / sum((a - mt) ** 2 for a in t)


def number(value, unit):
    return {"value": round(value, 6), "unit": unit}


HASHES = json.loads(sys.argv[1]) if len(sys.argv) > 1 else {}
if not HASHES or not all(re.fullmatch("[0-9a-f]{64}", h) for h in HASHES.values()):
    sys.exit('The first argument must be the model hashes, such as {"SpoilerActuator": "..."}')
runs = [read(name) for name in STROKES + OTHERS]

# The size of the damping branch: one curve per resistance, and all metrics in one run
size = {"id": "branch_size", "component": "FlightControlActuatorDemo.Examples.SpoilerActuatorSag",
        "inputs": {"C_branch_uF": ", ".join(map(str, SIZES)), "R_branch": ", ".join(map(str, RESISTANCES))}, "metrics": {}}
table = {(k, c, r): read(f"branch_{k}_{c}")["metrics"][f"deviation_{r}_ohm"]["value"] for k in KINDS for c in SIZES for r in RESISTANCES}
rows = []
for c in SIZES:
    for k in KINDS:
        for r in RESISTANCES:
            size["metrics"][f"{k}_{c}uF_{r}ohm"] = number(table[k, c, r], "V")
    filtered, unfiltered = (max(table[k, c, 1.5] for k in ("accel", "accel2L", other)) for other in ("sag2L", "unfiltered2L"))
    size["metrics"][f"worst_{c}uF"] = number(filtered, "V")
    rows.append([c, *[round(table[k, c, 1.5], 4) for k in KINDS], round(filtered, 4), round(unfiltered, 4)])
write_csv("branch_size", ["C_branch_uF", *[f"{k}_V" for k in KINDS], "filtered_V", "unfiltered_V"], rows)
for name, column in (("smallest_branch", -2), ("smallest_branch_unfiltered", -1)):
    # Smallest size from which every larger size stays within the limit in the acceleration and late
    # in the sag. This is stricter than the requirement, which permits short transients
    passes = [r[0] for r in rows if all(q[column] <= LINK for q in rows if q[0] >= r[0])]
    size["metrics"][name] = number(min(passes), "µF")
runs.append(size)

# The recommended design over all sag times, bus voltages and tolerances
sags = [read(r)["metrics"] for r in SAGS if r != "generated_c"]
runs.append({"id": "sag_times", "component": "FlightControlActuatorDemo.Examples.SpoilerActuatorSag", "inputs": {"runs": ", ".join(r for r in SAGS if r != "generated_c")},
             "metrics": {"largest_deviation": number(max(m["stroke_deviation"]["value"] for m in sags), "V"),
                         "longest_outside": number(max(m["longest_outside"]["value"] for m in sags), "ms"),
                         "lowest_rate": number(min(m["lowest_rate"]["value"] for m in sags), "mm/s")}})

# The laboratory test: the size of each swing, measured and calculated
with (ROOT / "data" / "measured_link_oscillation.csv").open() as f:
    points = [(float(r["time_s"]), float(r["link_change_V"])) for r in csv.DictReader(f)]
swings, frequency, growth = oscillation(*zip(*points))
write_csv("rig_measured", ["time_s", "swing_V"], [[round(a, 5), round(b, 4)] for a, b in swings])
measured = {"id": "rig_measured", "kind": "reference", "csv": "rig_measured.csv", "inputs": {"C_filter": 500e-6},
            "source": "Awan, 2011, figure 2.12, read from the published trace",
            "metrics": {"frequency": number(frequency, "Hz"), "growth": number(growth, "1/s"),
                        "first_swing": number(swings[0][1], "V"), "last_swing": number(swings[-1][1], "V")}}
with (RUNS / "rig.csv").open() as f:
    curve = [(float(r["time_s"]), float(r["link_change_V"])) for r in csv.DictReader(f)]
curve = [p for p in curve if p[0] > 0.0005]
turns = [curve[i] for i in range(1, len(curve) - 1) if (curve[i][1] - curve[i - 1][1]) * (curve[i + 1][1] - curve[i][1]) < 0]
write_csv("rig_swings", ["time_s", "swing_V"], [[round(a, 5), round(b, 4)] for a, b in oscillation(*zip(*turns))[0]])
rig = next(r for r in runs if r["id"] == "rig")
rig["metrics"]["frequency_error"] = number(100 * abs(rig["metrics"]["frequency"]["value"] / frequency - 1), "%")
runs.append({**rig, "id": "rig_swings", "metrics": {}})

old = json.loads((RUNS / "run_record.json").read_text()) if (RUNS / "run_record.json").exists() else {}
models, extra = [], []
for r in runs:
    component = r.pop("component")
    r["model"] = component.split(".")[-1]
    r["model_hash"] = HASHES[r["model"]]
    r["csv"] = f"{r['id']}.csv"
    if component not in [m["component"] for m in models]:
        models.append({"id": r["model"], "component": component, "library": ".", "screenshots": []})
    for part in ("stroke", "entry"):
        if (RUNS / f"{r['id']}_{part}.csv").exists():
            extra.append({**r, "id": f"{r['id']}_{part}", "csv": f"{r['id']}_{part}.csv", "metrics": {}})
metrics = {r["id"]: r["metrics"] for r in runs}
runs += [*extra, measured]
kernel = re.search(r'kernel = "(.*?)"', (ROOT / "Project.toml").read_text()).group(1)
tests = old.get("tests", {})
if "--tests-passed" in sys.argv:
    tests = {"passed": True, "groups": ["Generated", "Link", "Sag", "Corners", "Data", "Code"], "log": "runs/tests.log", "model_hashes": HASHES}
elif tests.get("model_hashes") != HASHES:
    tests = {"passed": False, "note": "the model changed after the last test run"}
acceptance = []
for about, checks in CHECKS.items():
    done = []
    for run, metric, op, limit in checks:
        value = metrics[run][metric]["value"]
        done.append({"about": about, "run": run, "metric": metric, "op": op, "limit": limit, "value": value, "met": OPS[op](value, limit)})
        if not done[-1]["met"]:
            print("NOT MET", run, metric, value, op, limit)
    print(f"{sum(a['met'] for a in done)} of {len(done)}: {about}")
    acceptance += done
# The registered version of the motor library that Manifest.toml resolved to
library = re.search(r'\[\[deps\.ElectricDriveDemoComponents\]\](.*?)(?=\n\[\[|\Z)', (ROOT / "Manifest.toml").read_text(), re.S).group(1)
library = {k: re.search(rf'^{k} = "(.*?)"', library, re.M).group(1) for k in ("version", "git-tree-sha1")}
record = {"dyad_version": kernel, "library": {"name": "ElectricDriveDemoComponents", **library}, "platform": platform.system(), "date": datetime.date.today().isoformat(),
          "tests": tests, "acceptance": acceptance, "runs": runs, "models": models}
for m in models:
    before = next((o for o in old.get("models", []) if o["id"] == m["id"]), {})
    m.update({k: before.get(k, []) for k in ("screenshots", "live")})
if "captures" in old:
    record["captures"] = old["captures"]
(RUNS / "run_record.json").write_text(json.dumps(record, indent=1, ensure_ascii=False) + "\n")
