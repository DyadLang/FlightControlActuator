# Data sources

What the model takes from published work, how the values were converted, and which results the
data supports.

## A. Published actuator and filter

K. P. Louganski, *Modeling and Analysis of a DC Power Distribution System in 21st Century
Airlifters*, master's thesis, Virginia Tech, 30 September 1999.
[Document](https://vtechworks.lib.vt.edu/bitstreams/61d98ef2-e529-4952-9314-a60c7507d0d4/download),
read 30 December 2026. The thesis names Lockheed Martin Control Systems as the source of the
actuator parameters. It has no license statement for reuse, so this repository cites values and
doesn't copy figures or files.

The actuator moves an inboard spoiler from a 270 V bus. Tables A.5 to A.7 and section 4.4.2 give:

| Quantity | Published | In the model |
|---|---|---|
| Filter | 300 µH with 0.1 Ω, 25 µF with 0.01 Ω, 0.12 Ω in series | the same |
| Increased damping resistance | 0.65 Ω in series | `R_damping = 0.65` |
| Motor resistance and inductance (DC equivalent) | 0.5 Ω, 0.45 mH | 0.25 Ω and 0.225 mH per phase |
| Back-EMF constant (DC equivalent) | 0.129 V·s/rad | flux 14.9 mWb with 5 pole pairs |
| Current limit | 19.3 A | 22.29 A peak phase current, 19.3 × 2/√3 |
| Rotor inertia, drag | 2.43×10⁻⁴ in·lb·s², 3.125×10⁻⁴ in·lb·s | 2.746×10⁻⁵ kg·m², 3.531×10⁻⁵ N·m·s |
| Motor turn per ram travel | 249.6π rad/in | 30 872 rad/m |
| Actuator stiffness | 9.0×10⁵ lbf/in | 1.576×10⁸ N/m |
| Ram mass, drag | 5.43×10⁻³ lbf·s²/in, 15 lbf·s/in | 0.951 kg, 2627 N·s/m |
| Panel inertia, damping | 36.2 in·lb·s², 1702 in·lb·s | 4.09 kg·m², 192.3 N·m·s |
| Horn radius | 4.9 in | 0.12446 m |
| Horn and structure stiffness | 1.0×10⁶ and 5.0×10⁵ | 5.838×10⁷ N/m, the two in series |
| Speed limit | 6.8 V over 3.82 mV·s/rad | 1780 rad/s, or 57.66 mm/s |
| Position gain | 76 × 1.6 V/in, over 3.82 mV·s/rad | 40.6 1/s |
| Stroke | 1.5 in, 18° | 38.1 mm |

What to know about the filter:

- **It comes from the stability study in section 4.4.2.** Table A.4 lists another input filter for
  the same actuator, 10 µH and 1 mF. By the formula `R C V²/L`, its limit is hundreds of kilowatts, so
  we don't expect it to oscillate. The small filter shows the problem. It isn't the only published
  choice.
- **The source doesn't claim that 0.65 Ω is enough on an ideal bus.** It reports (page 92) that the
  system is still unstable with the ideal bus and stable with the impedance of the real bus. It also
  reports that the real bus clearly reduces the oscillation of the original filter. This model has an
  ideal bus. A real bus isn't always better: in this model, resistance in the bus reduces the
  oscillation, but 100 µH and 50 mΩ increase it (the runs `published_bus` and
  `published_resistive_bus`).

Decisions that the source doesn't settle:

- **Pole pairs.** The source describes the motor by a DC equivalent and gives no pole number. Five
  pairs are assumed. The number decides how much rate field weakening can recover, and it changes the
  stability of the link in the sag.
- **Stiffness units.** The table prints in·lb/rad for the horn and the structure. Read as lbf/in,
  they reproduce the published deflection of 0.4° with the spoiler closed. Read as printed, they
  don't. The model uses lbf/in.
- **Air load.** The force comes from the motor current in the plot of the opening and closing strokes
  (figure 5.3): 10.6 A when closed, about 4.15 A at 10° and 1.6 A at 18°. The reading error is about
  0.2 A. The published gear efficiency of 0.85 isn't a separate part of the model. The force includes
  the gear loss instead: 43.3, 16.5 and 6.25 kN. The load pushes the spoiler open. In the same figure,
  the motor returns power while the spoiler opens, and its power rises while the spoiler closes.
- **Controllers.** The sampled current loop, the speed loop and field weakening are ours. The published
  controller is in `PublishedActuator`.

**Comparison.** `PublishedActuator` repeats the published simulation, with its own motor equivalent
and controller. The published plot (figure 4.31) shows a link voltage between about 145 V and
385 V during the acceleration, and full speed after about 21 ms. The model gives 138 V to 386 V and
20.0 ms. This is agreement between two simulations, not a measurement.

## B. Measured oscillation of a drive behind an LC filter

A.-B. Awan, doctoral thesis, Institut National Polytechnique de Lorraine, Nancy, 2011,
[HAL tel-01749453](https://hal.univ-lorraine.fr/tel-01749453v1/document), read 30 December 2026. We found no
license for the figures. `measured_link_oscillation.csv` holds our own readings of 52 peaks from
the oscilloscope trace in figure 2.12 (no stabilization), with a reading error of about 0.1 V and
2 ms.

The rig is a 200 V supply, a filter of 39.5 mH, 1.1 Ω and 500 µF, and a permanent-magnet motor at
constant speed. Its current steps from 5.66 A to 6.56 A (power-invariant scaling, which is 4.62 A to
5.36 A peak). The drive samples at 100 µs and filters the measured link voltage at 600 rad/s.

**Comparison.** `DriveTestRig` uses the same `MotorDrive` as the spoiler actuator, with the data
of the rig. No parameter was adjusted to fit.

| Quantity | Measured | Model |
|---|---|---|
| Frequency | 32.4 Hz | 35.3 Hz |
| Growth rate | 1.06 1/s | 1.26 1/s |
| First swing | 2.5 V | 3.5 V |
| Supply current before and after the step | 2.23 A, 2.75 A | 2.31 A, 2.71 A |
| 1000 µF instead of 500 µF | stable in the published analysis | stable |

**What doesn't agree.** The thesis also shows two tests with an added stabilizing control. The
measured oscillation then decays at about 10 1/s and 46 1/s. The model gives about 2 1/s and
23 1/s with our version of that control. We didn't find the cause. This control isn't part of the model or of
any conclusion.

The rig oscillates at 32 Hz and about 0.5 kW. The actuator oscillates at 1.8 kHz and up to 4.6 kW.
The rig also filters the measured link voltage at 600 rad/s. The drive of the actuator model doesn't,
because its source describes no such filter. Only field weakening has a voltage filter, which is ours.
The rig has no field weakening. The measurement therefore supports the mechanism. It doesn't validate
the drive at 1.8 kHz or the voltages of the spoiler actuator, and we found no measured data for them.

The growth rate is weak evidence. It is a small difference between the damping and the effect of the
constant power, so a few percent in the filter resistance can change it by half.

## C. Supply limits

MIL-STD-704F, *Aircraft Electric Power Characteristics*, 12 March 2004, 270 V DC: 250 V to 280 V in
steady state, and a ripple amplitude of at most 6 V. The standard sets these limits at the
terminals of the equipment. Applying the 6 V to the link inside the equipment is our requirement.

The 6 V is a limit for steady state. Transients have their own limits, and a normal transient may
reach 200 V for 10 ms. We apply the 6 V while the motor accelerates and after the sag has settled.
A transient of the link may last 10 ms and reach 60 V from the bus at most. The envelope of a normal
transient (figure 16) holds 200 V for 10 ms, and it reaches 330 V, which is 60 V above nominal. The lasting
sag to 200 V is an abnormal case and a stricter example of our own.

The second requirement is also ours: in the sag, the ram keeps 95 % of the published speed
limit, which is 54.8 mm/s, until the position loop slows it down. An earlier version rounded this up to
55 mm/s without a reason. The lowest saved rate of the final
design is 54.83 mm/s, so there is almost no margin.
