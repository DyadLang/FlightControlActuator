# Technical notes: supply stability of an electric spoiler actuator

The numbers come from the saved runs in `runs/`, unless the text names another source. Run names are in `code style`.

## The mechanism

A drive with a fast current loop holds its power. If the link voltage V falls, the current rises. For small changes, the drive behaves like a negative resistance of −V²/P. This cancels the damping of the input filter. For an ideal constant-power load, the filter becomes unstable above

```
P_max = R · C · V² / L
```

where R is the series resistance, C the capacitance and L the inductance of the filter. The published filter (0.22 Ω, 25 µF, 300 µH) has a limit of 1.3 kW at 270 V. While the motor accelerates, the drive takes up to 4123 W. The link then oscillates at about 1.9 kHz, between 165 V and 369 V (`published`).

The formula explains the problem, but it is not a design criterion. Late in the stroke, the same filter is calm at more than 2 kW. The drive samples its current loop every 25 µs, so at 1.9 kHz it is not an ideal load.

## Five designs

Largest deviation of the link from a constant 270 V bus, while the motor accelerates:

| Design | Nominal | Twice the inductance |
|---|---|---|
| Published filter | 105.0 V | 173.5 V |
| Current loop at 1 kHz instead of 2 kHz | 11.8 V | 108.2 V |
| 0.65 Ω in series | 17.6 V | 29.8 V |
| Filtered voltage measurement, 600 rad/s | 10.8 V | 13.1 V |
| Branch of 150 µF and 1.5 Ω | **4.5 V** | **5.5 V** |

The designs fail for different reasons. The resistor mainly has a voltage drop of 13.1 V. The slow loop oscillates only with twice the inductance. The filtered measurement needs no new parts, but the controller uses an old voltage when the bus falls. The link then changes by 215 V and the current reaches 67 A (`voltage_filter_sag`).

The limit of 6 V is the ripple amplitude that MIL-STD-704F allows on a 270 V bus in steady state. Here it applies to the total deviation inside the equipment, which is stricter.

## Field weakening adds a second oscillation

At 200 V, the motor cannot reach its rate without field weakening: the lowest rate is 45 mm/s. Field weakening raises it to 56 mm/s. But it calculates the d-axis current from the link voltage, so it reacts to the oscillation of the filter. With twice the inductance and a 50 µF branch, the link oscillates by 18.5 V at less than 1 kHz. Without field weakening, the same filter is stable (1.9 V).

This sets the branch size. The acceleration at nominal inductance needs 40 µF. All conditions with twice the inductance need 100 µF. Capacitors 20 % below nominal then require the next larger size, 150 µF (`sag_2L_low_C`).

## The exceptions

The link leaves the 6 V band in two short transients.

- **The start of the sag.** The bus falls by 70 V in 1 ms. The link follows late, with a deviation of 10.2 V, and is outside the band for 1.2 ms. With twice the inductance, the values are 17.6 V and 2.0 ms.
- **The stop of the ram.** With twice the inductance, the falling current causes 9.8 V for 0.5 ms. With the nominal inductance, the deviation is 4.7 V.

A larger capacitor does not remove these transients. The standard has separate limits for transients, and we did not set one for the link.

## What surprised us

- An early version checked only the first part of the closing stroke. A 100 µF branch passed. Just before the spoiler closes, the air load and the power are highest, and that branch oscillated with low-tolerance capacitors.
- Inductance in the bus is harmful. 100 µH and 50 mΩ increase the deviation of the published filter to 119 V. Resistance alone helps: 0.2 Ω gives 21 V. The branch stays at 5.0 V (`damped_bus`).

## Sensitivity to the motor

The source gives no number of pole pairs. The model assumes five. With four pairs, field weakening reaches the current limit, and the lowest rate in the sag is 53 mm/s. With six pairs, it is 57 mm/s. The rate in the sag is therefore a property of the assumed motor.

Field weakening also costs heat. The copper loss late in the stroke is 183 W instead of 35 W.

## Comparison with published data

The published simulation of this actuator shows a link voltage between about 145 V and 385 V. With the same controller, this model gives 138 V to 386 V.

A laboratory test of another drive behind an LC filter gives a measurement. The model gives 35.3 Hz against 32.4 Hz, and the amplitude grows at 1.26 1/s against 1.06 1/s. The simulated swing is larger. The growth rate is weak evidence, because a few percent in the filter resistance can change it by half. The same source shows two tests with a stabilizing control. Our version of that control does not reproduce them, and we did not find the cause.

The test supports the mechanism. Its frequency is about 50 times lower. No measured data for the link voltage of the spoiler actuator.

## Next steps

None of these steps is done.

1. **Measure the impedance of the filter and the drive at the link.** It would show the stability margin directly and replace the formula above. It needs a drive on a test bench.
2. **Filter the voltage that field weakening uses.** It could remove the second oscillation and allow a smaller capacitor. The risk is the response at the start of a sag.
3. **Add the capacitor and winding temperatures.** They show how long the branch and the motor can operate in a sag. This needs the ripple current rating of the capacitor and the thermal data of the motor.
