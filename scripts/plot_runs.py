"""Draws media/sag_comparison.svg from the saved runs. Needs matplotlib.

    python3 scripts/plot_runs.py
"""
import csv, pathlib
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

ROOT = pathlib.Path(__file__).resolve().parent.parent
CASES = [("rated", "270 V", "#050033", "-"), ("sag", "sag to 200 V", "#D9480F", "-"),
         ("recovered", "sag, field weakening on", "#372CD5", "--")]
PANELS = [("supply_V", "Supply (V)", (180, 290)), ("rate_mm_s", "Ram rate (mm/s)", (0, 125)),
          ("voltage_use", "Voltage use (–)", (0, 1.15)), ("i_d_A", "d-axis current (A)", (-30, 8)),
          ("i_q_A", "q-axis current (A)", (-45, 45))]

plt.rcParams.update({"font.size": 10, "svg.hashsalt": "runs", "axes.spines.top": False, "axes.spines.right": False})
fig, axes = plt.subplots(len(PANELS), 1, figsize=(8, 10), sharex=True)
for name, label, color, style in CASES:
    with open(ROOT / "runs" / f"{name}.csv") as f:
        rows = list(csv.DictReader(f))
    t = [float(r["time_s"]) for r in rows]
    for ax, (key, _, _) in zip(axes, PANELS):
        ax.plot(t, [float(r[key]) for r in rows], color=color, ls=style, lw=1.6, label=label)
for ax, (_, title, limits) in zip(axes, PANELS):
    ax.set_title(title, loc="left", fontsize=10)
    ax.set_ylim(*limits)
    ax.grid(alpha=0.25)
axes[0].legend(ncols=3, loc="lower right", bbox_to_anchor=(1, 1.0), frameon=False)
axes[-1].set_xlabel("Time (s)")
axes[-1].set_xlim(0, 1.8)
fig.suptitle("Actuator during a full stroke with a 20 kN load", x=0.01, ha="left", fontsize=12, fontweight="bold")
fig.tight_layout()
(ROOT / "media").mkdir(exist_ok=True)
fig.savefig(ROOT / "media" / "sag_comparison.svg", metadata={"Date": None})
