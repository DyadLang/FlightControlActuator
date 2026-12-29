# FlightControlActuatorDemo

<!-- story:start sources=5d5d8f3bdae4 body=83653e4312fc - generated from deck/deck.json; edit that and build the deck again -->
**Supply Voltage Sag Analysis of a Flight-Control Actuator.** System simulation of the supply, motor, controller, screw drive and control surface.

## Problem

The motor voltage must increase with the ram speed (the ram rate). At 100 mm/s with a 20 kN load, the motor needs more than 200 V can give. During this decrease in supply voltage (a voltage sag), the ram rate of the flight-control actuator falls to 82 mm/s.

`v_q = R_s i_q + ω_e (ψ_m + L_s i_d)`

q-axis motor voltage v_q. The electrical speed ω_e increases with the ram rate. A negative i_d decreases v_q.

**Significance**

- **A low surface rate adds phase lag.** If the surface is slower than the command, the stability margin of the flight-control loop decreases.
- **The supply voltage is not constant.** MIL-STD-704F defines limits for abnormal voltage transients on a 270 V system.
- **A recovery method can increase the motor loss.** Field weakening adds d-axis current. The additional current heats the motor.

**Requirement:** The steady ram rate must be 100 mm/s with a 20 kN load after the supply voltage decreases from 270 V to 200 V.

## Model and analyses

**Actuator.** A 270 V supply feeds a permanent-magnet motor. The motor drives a control surface through a gear and a screw. The controller contains position, speed and current loops.

![The actuator model](media/diagrams/ElectromechanicalActuator.png)

**Actuator with C code.** The top level is the same. In the controller, C code replaces the position loop, the speed loop and field weakening.

![The actuator model with the generated C code](media/diagrams/ElectromechanicalActuatorGeneratedC.png)

1. **Full stroke at 270 V:** Transient simulation at 100 mm/s with a 20 kN load.
2. **Voltage sag:** The same stroke with a sag to 200 V, and a sweep from 150 V to 230 V.
3. **Change of the motor winding:** The sag to 200 V with fewer winding turns.
4. **Test of the C code:** The sag to 200 V with the generated controller code.

## Live demonstration

Paste this request into the Dyad Agent:

> In FlightControlActuatorDemo, run ElectromechanicalActuatorWindingTransient with turns = 1.0, 0.9 and 0.8. For each run, report the ram rate and the motor copper loss at 0.9 s. Do not change the source files.

**Before.** Original winding, field weakening on.

**After.** 0.8 times the turns, no field weakening.

## Verification

Source of the actuator data and limits of the analysis.

| Result | Value |
|---|---|
| Supply voltage, as in the NASA flight test | 270 V |
| Ram stroke, as in the NASA flight test | 105 mm |

**Reference:** NASA flight-test report NTRS 20010039533 for the size. MIL-STD-704F for the supply limits.

**Limits:** No measured data for a voltage sag. The motor data are examples. With 5 % more magnet flux than the controller data, the rate at 180 V is 94 mm/s.

## Conclusion

**Field weakening or a new winding keeps the steady ram rate of 100 mm/s at a 200 V supply.**

| Result | Value |
|---|---|
| Steady ram rate at 200 V with the original design | 82 mm/s |
| Copper loss at 100 mm/s with field weakening | 178 W |
| Copper loss at 100 mm/s with 0.8 times the winding turns | 39 W |

With the original actuator, the rate decreases during the voltage sag with a 20 kN load. Field weakening keeps the motor but increases the motor loss. The new winding needs 25 % more current for the same torque. The model does not calculate the motor temperature.
<!-- story:end -->

## Detailed results

![Supply, ram rate, voltage use and motor currents for three runs](media/sag_comparison.svg)

| Case (20 kN load, 100 mm/s command) | Steady rate | Lowest rate after the sag | Voltage use | d-axis / q-axis current | Copper loss |
|---|---|---|---|---|---|
| 270 V | 100.0 mm/s | – | 90 % | 0 / 11.4 A | 39 W |
| 250 V, lowest normal supply | 100.0 mm/s | – | 98 % | 0 / 11.4 A | 39 W |
| Sag to 200 V | **81.7 mm/s** | 73.8 mm/s | 100 % | 0 / 11.3 A | 38 W |
| Sag to 200 V, field weakening on | **100.0 mm/s** | 95.9 mm/s | 98 % | −21.5 / 11.4 A | 178 W |

At 200 V the inverter runs out of voltage and the actuator slows down. Field weakening is
one parameter. It costs 139 W more copper loss on top of about 2.3 kW from the supply. For
this stroke that is about 0.1 kJ. The C code generated from the same controller then flies
the same sag, and the surface angle differs by less than 10⁻⁶ degrees.

**The motor winding decides this result.** The magnet flux of 0.052 Wb is a design choice.
It just meets the rate at 250 V, so a loss of rate at 200 V is expected. With 0.8 times the
turns, the actuator doesn't slow down at 200 V. See [other
ways](#other-ways-to-recover-the-rate).

The command moves the surface from −30° to +30°. Under load the attachment flexes, and the
surface ends at 29.5°. The steady rate is read at 0.9 s, 0.4 s after the sag starts. The ram
speeds up in 50 ms and overshoots to 106.8 mm/s, below the controller's 110 mm/s limit. The
result tables come from `runs/run_record.json`.

### How deep can the sag be?

| Supply | Rate without field weakening | Peak current | Rate with field weakening | d-axis current | Copper loss | Peak current |
|---|---|---|---|---|---|---|
| 230 V | 94.2 mm/s | 21.7 A | 100.0 mm/s | −8.2 A | 59 W | 21.7 A |
| 200 V | 81.7 mm/s | 30.1 A | 100.0 mm/s | −21.5 A | 178 W | 25.8 A |
| 190 V | 77.6 mm/s | 40.0 A | 100.0 mm/s | −26.0 A | 242 W | 30.3 A |
| 180 V | 73.4 mm/s | **49.7 A** | 100.0 mm/s | −30.5 A | 318 W | 35.0 A |
| 170 V | 69.2 mm/s | **59.3 A** | 97.4 mm/s | −33.1 A | 368 W | 35.0 A |
| 160 V | 65.1 mm/s | **68.5 A** | 91.4 mm/s | −33.1 A | 368 W | 37.0 A |
| 150 V | 60.9 mm/s | **77.3 A** | 85.5 mm/s | −33.1 A | 368 W | **40.3 A** |

**Use the model down to 200 V without field weakening, and down to 170 V with it.** In
deeper sags the current reaches the 40 A rating when the supply falls, or passes it (bold),
and a real drive would trip. With field weakening, the rate holds down to about 175 V. Below
that, the 35 A limit on the current reference is reached, and the rate falls gradually.

The peak currents depend on how fast the supply falls, 1 ms here. A faster fall gives higher
peaks. They also depend on how the controller shares the voltage between the two axes.

### Other ways to recover the rate

- **A winding with fewer turns.** The parameter `turns` changes the winding and the data in
  both controllers. The resistance and the inductance follow its square, and the flux
  follows it directly. These are simulations of the sag to 200 V without field weakening:

  | Turns | Steady rate | Copper loss | q-axis current |
  |---|---|---|---|
  | 1.0 | 81.7 mm/s | 38 W | 11.3 A |
  | 0.9 | 91.0 mm/s | 38 W | 12.6 A |
  | 0.8 | 100.0 mm/s | 39 W | 14.2 A |

  With 0.8 times the turns, the motor runs cooler in the sag than with field weakening, at
  39 W instead of 178 W. But it's a new motor. It needs 25 % more current for the same
  torque, also at 270 V, and gives 20 % less torque at 40 A.
- **More of the inverter's voltage.** The controller uses 95 % of the linear range. All of
  it gives 86 mm/s, and six-step operation gives 95 mm/s, estimated from the motor
  equations. Neither is enough alone.

Field weakening needs no new hardware, and it also covers sags that are too deep for the
0.8-turn winding.

## Parts of the model

`ElectromechanicalActuator` connects these parts:

- `AircraftSupply`: ideal DC source with a voltage sag.
- `CurrentControlledPMSM` from
  [ElectricDriveDemoComponents](https://github.com/DyadLang/ElectricDriveDemoComponents):
  permanent-magnet motor in d/q coordinates, averaged inverter and a 20 kHz current
  controller.
- `LeadScrewDriveTrain`, also from that library: 5:1 gearbox and 5 mm lead ball screw, with
  friction for 90 % efficiency at 20 kN.
- `ControlSurface`: surface inertia, 0.1 m horn and a flexible attachment.
- `ActuatorController`: 5 Hz position loop, 40 Hz speed loop and field weakening, sampled at
  2 kHz.

The controller has three interchangeable forms: sampled Dyad blocks, the generated C, and a
continuous twin for stability margins.

## Run it

You need Dyad 3.6.0. `Pkg.instantiate()` installs the libraries from the JuliaHub package
server, including the add-ons `DiscreteComponents` and `DyadControlSystems`.

```julia
using FlightControlActuatorDemo.Examples
ElectromechanicalActuatorRatedTransient()                      # 270 V
ElectromechanicalActuatorSagTransient()                        # sag to 200 V
ElectromechanicalActuatorSagTransient(field_weakening = true)  # recovered
ElectromechanicalActuatorSagTransient(V_drop = 50)             # a smaller sag
ElectromechanicalActuatorWindingTransient(turns = 0.8)         # 0.8 times the winding turns
ElectromechanicalActuatorSupplyReturnsTransient()              # the supply returns at 0.8 s
ElectromechanicalActuatorFluxErrorTransient()                  # 5 % more flux than assumed
ElectromechanicalActuatorCruisePositionMargins(V_nominal = 250)  # stability margins
```

The first run compiles the model and takes a few minutes. Later runs take about 10 seconds.

## Stability margins

From the continuous twin, linearized at a steady 100 mm/s against 20 kN, where no limit is
active.

| Loop | Phase margin | Gain margin |
|---|---|---|
| Position | 88° | 27.7 dB |
| Speed, position loop open | 64° | 16.4 dB |

The supply voltage doesn't change these margins. The model assumes that the inverter
delivers exactly the commanded voltage while it is below the limit, as if it corrected
perfectly for the DC voltage. A real inverter does this less well. These margins don't
describe the 200 V case, where the limit is active. Judge that case from the time response.

For a 5° surface step, the sampled controller and the twin end within 0.001° of each other.
The surface stops at 4.87°, because the attachment flexes under the aerodynamic load.

## Generated C

`c/` holds the outer controller as C, generated from the Dyad component `OuterController`.
After you change the controller, regenerate it:

```
julia +dyad-3.6.0 --project=. scripts/generate_c.jl
```

`ElectromechanicalActuatorGeneratedCTransient` compiles the C and runs it inside the
actuator model, once per 0.5 ms tick. It needs a C compiler (`cc`, or the one in `CC`). The
20 kHz current controller isn't exported.

## Accuracy

The load of 20 kN is about a third of the maximum load of the actuator in the NASA report.
The published data show that the sizes are realistic. They don't validate the rate during a
sag: we found no public measurement of an actuator during a supply sag. The automated tests
check only that the equations are implemented correctly.

**If the controllers have the wrong motor data.** Field weakening is computed from motor
data, without feedback from the voltage. With 5 % more magnet flux than both controllers
assume, the rate at 200 V still holds at 100.0 mm/s, but the drive then uses all of its
voltage and copper loss rises to 221 W. With 10 % more, the rate falls to 88 mm/s. In a
deeper sag to 180 V, 5 % more is already enough to lower it, to 94 mm/s. Production drives
usually add a voltage feedback loop for this.

**One criterion isn't met as written.** The voltage command should never exceed the inverter
limit. When the supply falls 70 V in 1 ms, the controller still uses a voltage sample from
before the fall, so the command passes the limit by 3.5 % for less than 1 ms. The inverter
clips it, and the motor voltage never exceeds the limit. The peak motor current stays below
the 40 A rating in every case at 200 V.

## Left out

PWM ripple, inverter losses, iron loss, supply impedance, motor heating, backlash, gearbox
inertia, magnetic saturation, redundancy and failure monitoring. These matter most for the
sag:

- **Supply.** It is ideal, so the sag doesn't deepen when the actuator draws more current.
  In the recovered case that is 12.0 A instead of 8.4 A: about 2.9 A to hold the power at a
  lower voltage, and 0.7 A for the extra copper loss. It also takes current back, up to 24 A
  for about 1 ms when the sag starts without field weakening. A real aircraft supply may
  not, and the inverter's capacitor and any blocking diode change what the inverter sees.
- **Inverter shutdown.** At full rate the motor's line-to-line voltage peaks at 226 V, above
  the 200 V supply. If the inverter switches off during the sag, the motor feeds current
  back through the diodes and brakes the ram.
- **Magnets and heat.** A lasting negative d-axis current can demagnetize hot magnets. It
  also heats the winding: moving back and forth at full rate through a 7 s sag would add up
  to 1 kJ.
- **Horn.** It is linear, so ram travel over horn radius is the surface angle, also at 30°.

## Parameters

| Parameter | Value | Source |
|---|---|---|
| Supply | 270 V, 250–280 V in steady state | MIL-STD-704F |
| Sag | 200 V for less than 7 s, 1 ms fall | Design choice inside the abnormal limits of MIL-STD-704F. It isn't a normal transient |
| Load and rate | 20 kN at 100 mm/s | Design choice |
| Stroke | 105 mm, −30° to +30° at the surface | NASA report, about 4.125 in |
| Screw | 5 mm lead, 6×10⁻⁵ kg·m², 90 % efficient at 20 kN | Design choice |
| Motor | 4 pole pairs, 0.2 Ω, 0.5 mH, 0.052 Wb, 2×10⁻⁴ kg·m², 40 A peak | Design choice |
| Usable voltage | 95 % of the linear modulation range, and field weakening plans with 98 % of that | Design choice |
| Largest current reference | 35 A | 12.5 % below the rating, for overshoot |
| Surface | 3 kg·m², 0.1 m horn, 2×10⁷ N/m attachment | Design choice |

## Tests and saved runs

The environment variable `GROUP` selects one group of tests: `Generated`, `Stroke`, `Code`
or `Loops`. The groups can run at the same time. `scripts/save_runs.jl` saves the runs,
`scripts/run_record.py` checks them against the acceptance numbers, and
`scripts/plot_runs.py` draws the plot above.

## References

- Jensen, Jenney, Raymond and Dawson, *Flight Test Experience with an Electromechanical
  Actuator on the F-18 Systems Research Aircraft*, NASA, [NTRS
  20010039533](https://ntrs.nasa.gov/citations/20010039533). Used only to check that the
  sizes are realistic.
- MIL-STD-704F, *Aircraft Electric Power Characteristics*.

## Slides

`deck/deck.html` opens in a browser and works offline. `deck/deck.pdf` is a copy. After
`scripts/run_record.py`, run `scripts/deck_data.py` to split the sweep for the charts.
