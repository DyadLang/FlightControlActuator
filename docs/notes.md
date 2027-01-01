# Technical notes: supply stability of an electric spoiler actuator

The numbers come from the saved runs in `runs/`. Run names are in `code style`.

## The mechanism

A drive with a fast current loop holds its power. If the link voltage V falls, the current rises. The drive behaves like a negative resistance of −V²/P and cancels the damping of the input filter. For an ideal constant-power load, the filter becomes unstable above

```
P_max = R · C · V² / L
```

where R is the series resistance, C the capacitance and L the inductance of the filter. The published filter (0.22 Ω, 25 µF, 300 µH) has a limit of 1.3 kW at 270 V. While the motor accelerates, the drive takes up to 4123 W. The link then oscillates at about 1.8 kHz, between 165 V and 369 V (`published`).

At 1.8 kHz, the sampled current loop is not an ideal load, so the formula is not a design criterion.

## Designs for the acceleration

Largest deviation of the link from a constant 270 V bus, while the motor accelerates:

| Design | Nominal | Twice the inductance |
|---|---|---|
| Published filter | 105.0 V | 173.5 V |
| Current loop at 1 kHz instead of 2 kHz | 11.8 V | 108.2 V |
| 0.65 Ω in series | 17.6 V | 29.8 V |
| Slow voltage measurement in the drive, 600 rad/s | 10.8 V | 13.1 V |
| Branch of 100 µF and 1.5 Ω | **4.6 V** | **5.8 V** |

The resistor mainly has a voltage drop of 13.1 V. With the slow measurement, the drive uses an old voltage when the bus falls. The link then changes by 195 V (`voltage_filter_sag`).

The 6 V is the ripple amplitude that MIL-STD-704F allows on a 270 V bus in steady state. Here it applies inside the equipment.

## Field weakening adds a second oscillation

At 200 V, the motor needs field weakening to keep its rate. Without it, the rate falls to 44 mm/s. But field weakening calculates the d-axis current from the link voltage.

A 75 µF branch meets the limit at 270 V with twice the inductance (5.9 V, `cause_270V`). In the sag, the same filter is calm at first. In the last 3 mm of the stroke, the air load is highest and the link oscillates by 10.7 V (`cause_unfiltered`). The frequency is 1.0 kHz, which is half the sample rate of the outer controller. Two changes show the cause:

- Without field weakening, the deviation is 2.2 V, but the ram is too slow.
- With a filter only on the voltage that field weakening reads, it is 3.0 V, at the full rate (`cause_filtered`).

A filter with one bandwidth is not sufficient. At 500 rad/s, the field weakening current is late when the bus falls, and the rate drops to 52.6 mm/s. At 2000 rad/s, a motor with three pole pairs and low capacitors oscillates for 341 ms.

The design uses a filter with two speeds. It follows a falling voltage at once and a rising voltage at 300 rad/s. The cost is sensitivity to noise, because it follows each short dip.

For the branch, we used a stricter rule than the requirement: no transient above 6 V in the acceleration or late in the sag. The smallest branch is then 75 µF, and capacitors 20 % below nominal require 100 µF (`sag_2L_low_C`). The requirement alone also permits 50 µF with nominal capacitors (`sag_2L_50uF`).

## Transients

The link leaves the 6 V band for 1.8 ms when the bus falls by 70 V in 1 ms. The largest deviation is 9.0 V. Over other sag times, bus voltages of 250 V to 280 V, twice the inductance and low capacitors, the worst values are 4.3 ms, 23.9 V and a rate of 54.9 mm/s. The limits of 10 ms and 60 V come from the envelope of a normal transient in MIL-STD-704F.

## What surprised us

- **More capacitance was the wrong solution.** An earlier version used 150 µF and no voltage filter, and met every check with five pole pairs. With four pairs, the link oscillated for 299 ms.
- **One sag time is not a test.** The next version had a filter with one speed. It met the requirement for a sag at 0.35 s, but not at 0.10 s (53.4 mm/s).
- **Inductance in the bus is harmful.** 100 µH and 50 mΩ increase the deviation of the published filter to 119 V. The branch stays at 5.0 V.

## Limits of the design

- **Pole pairs.** The source gives no number, and the model assumes five. With four pairs, the current limit holds the rate at 54 mm/s. The link is stable with three to six pairs.
- **Magnet flux.** With 5 % more flux, the rate drops to 53.3 mm/s for a short time after an early sag. The requirement is 54.8 mm/s.
- **Margin to 6 V.** It is small (5.8 V during the acceleration). With switching ripple and a real bus, it can be smaller.
- **Heat.** Field weakening increases the copper loss late in the stroke from 42 W to 171 W.

## Comparison with published data

The published simulation of this actuator shows a link voltage between about 145 V and 385 V. With the same controller, this model gives 138 V to 386 V.

A laboratory test of another drive behind an LC filter gives a measurement. The model gives 35.3 Hz against 32.4 Hz, which the filter mainly sets. The simulated swing is larger. Two tests with a stabilizing control do not agree, for an unknown reason.

The test supports the mechanism at a frequency about 50 times lower, without field weakening. No measured data for the link voltage of the spoiler actuator.

## Next steps

None of these steps is done.

1. **Measure the impedance of the filter and the drive at the link, with field weakening on.** It would show the stability margin directly.
2. **Get the pole number and the flux tolerance of the motor.** They decide whether the ram can keep 95 % of its speed in the sag.
3. **Add the capacitor and winding temperatures.** They show how long the actuator can operate in a sag.
