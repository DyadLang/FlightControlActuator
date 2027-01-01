# Technical notes: supply stability of an electric spoiler actuator

The numbers come from the saved runs in `runs/`, with their names in `code style`.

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

The resistor mainly causes a voltage drop. With the slow measurement, the drive uses an old voltage when the bus falls, and the link changes by 198 V (`voltage_filter_sag`).

The limits come from MIL-STD-704F, and here they apply inside the equipment. 6 V is the ripple amplitude on a 270 V bus. 10 ms and 60 V come from the envelope of a normal transient.

## Field weakening adds a second oscillation

At 200 V, the motor needs field weakening to keep its rate. Without it, the rate falls to 44 mm/s. But it calculates the d-axis current from the link voltage.

With twice the inductance, a 75 µF branch is stable at 270 V (`cause_270V`). In the sag, the same filter is calm at first. In the last 3 mm, where the air load is highest, it oscillates by 10.7 V (`cause_unfiltered`). The frequency is 1.0 kHz, which is half the sample rate of the outer controller. Two changes show the cause:

- Without field weakening, the deviation is 2.2 V, but the ram is too slow.
- With a filter only on the voltage that field weakening reads, it is 3.0 V, at the full rate (`cause_filtered`).

A filter with one bandwidth is not sufficient. At 500 rad/s, the current is late when the bus falls, and the rate drops to 52.6 mm/s. At 3000 rad/s, the rate is still too low after an early sag (54.67 mm/s), and a motor with four pole pairs oscillates for 367 ms.

The design uses a filter with two speeds. It follows a falling voltage at once and a rising voltage at 1000 rad/s. The samples of the oscillation are alternately low and high. After a low sample, the output recovers by only 39 % before the next one, so field weakening reads a smaller oscillation. The cost: after a short dip, from noise or at the start of a sag, the output is too low for some milliseconds. Field weakening then takes more current than necessary, and the ram is slower.

For the branch, we used a stricter rule: no transient above 6 V in the acceleration or late in the sag. The smallest is then 100 µF. The requirement alone also permits 50 µF with nominal capacitors (`sag_2L_50uF`).

## Transients

The link leaves the 6 V band for 1.8 ms when the bus falls by 70 V in 1 ms. The largest deviation is 9.0 V. Over other sag times, bus voltages of 250 V to 280 V, twice the inductance and low capacitors, the worst values are 5.8 ms, 24.1 V and a rate of 54.83 mm/s. The requirement is 54.78 mm/s.

## What surprised us

- **More capacitance was the wrong solution.** An earlier version used 150 µF and no voltage filter. It was stable with five pole pairs, but with four, the link oscillated for 299 ms.
- **The sag time matters.** Two earlier versions met the requirement only at the saved sag times. In one, all these sags started exactly at a sample of the controller.

## Limits of the design

- **Pole pairs.** The model assumes five, because the source gives no number. With four, the rate is only 53.7 mm/s. With three and the worst filter values, the link also oscillates.
- **Magnet flux.** With 1 % more flux, the lowest rate is 54.82 mm/s. With 2 %, it is 54.55 mm/s, which is too low.
- **Fall time.** If the bus falls in 0.2 ms instead of 1 ms, the link goes 55 V from the bus, and the rate drops to 54.67 mm/s.
- **Margin to 6 V.** It is small (5.9 V during the acceleration, with low capacitors). A real bus and switching ripple can decrease it.
- **Heat.** Late in the stroke, field weakening increases the copper loss from 42 W to 171 W.

## Comparison with published data

The published simulation of this actuator shows a link voltage between about 145 V and 385 V. With the same controller, this model gives 138 V to 386 V.

For a laboratory test of another drive behind an LC filter, the model gives 35.3 Hz against 32.4 Hz measured. The filter mainly sets this frequency. The simulated swing is larger. Two tests with a stabilizing control do not agree, and the reason is unknown.

The test supports the mechanism, but at a frequency about 50 times lower and without field weakening. No measured data for the link voltage of the spoiler actuator.

## Next steps

None of these steps is done.

1. **Measure the impedance of the filter and the drive at the link, with field weakening on.**
2. **Get the pole number and the flux tolerance of the motor.** They decide whether the ram can keep 95 % of its speed in the sag.
3. **Add the capacitor and winding temperatures.** They show how long the actuator can operate in a sag.
