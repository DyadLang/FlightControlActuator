# FlightControlActuator

A 270 V electromechanical actuator for a flight-control surface, in [Dyad](https://juliahub.com/products/dyad). One model holds the motor, inverter, mechanics and controller. It answers one design question: **does the actuator still meet its rate when the supply voltage sags, and what does it cost to recover it?**

![Supply, ram rate, voltage use and motor currents for three runs](media/sag_comparison.svg)

| Case (20 kN load, 100 mm/s command) | Steady rate | Voltage use | d-axis / q-axis current | Copper loss |
|---|---|---|---|---|
| 270 V | 100.0 mm/s | 90 % | 0 / 11.4 A | 39 W |
| 250 V, lowest normal supply | 100.0 mm/s | 98 % | 0 / 11.4 A | 39 W |
| Sag to 200 V | **81.7 mm/s** | 100 % | 0 / 11.3 A | 38 W |
| Sag to 200 V, field weakening on | **100.0 mm/s** | 98 % | −21.5 / 11.4 A | 178 W |

At 200 V the inverter runs out of voltage and the actuator slows down. Field weakening is one parameter. It brings the rate back, and costs 139 W more copper loss on top of about 2.3 kW from the supply. Over a 7 s sag that is about 1 kJ of extra heat in the motor. The C code generated from the same controller then flies the same sag, and the surface angle differs by less than 10⁻⁶ degrees.

The surface moves from −30° to +30°. The rate is read at 0.9 s, 0.4 s after the sag starts. The ram speeds up in 50 ms and overshoots to 106.8 mm/s, below the controller's 110 mm/s limit. All numbers come from `runs/run_record.json`.

### How deep can the sag be?

| Supply, field weakening on | Rate | d-axis current | Copper loss |
|---|---|---|---|
| 230 V | 100.0 mm/s | −8.2 A | 59 W |
| 200 V | 100.0 mm/s | −21.5 A | 178 W |
| 180 V | 100.0 mm/s | −30.5 A | 318 W |
| 170 V | 97.4 mm/s | −33.1 A | 368 W |
| 150 V | 85.5 mm/s | −33.1 A | 368 W |

Down to about 175 V the rate holds. Below that, the 35 A limit on the current reference is reached, and the rate falls gradually. At 160 V and below, the current briefly passes the motor's 40 A rating when the supply falls.

### Other ways to recover the rate

- **A winding with fewer turns.** By hand calculation, 0.8 times the turns gives 102.6 mm/s at 200 V with no field weakening and the same copper loss. It draws 14.2 A instead of 11.4 A all the time, so the inverter has to be larger.
- **More of the inverter's voltage.** The controller uses 95 % of the linear range. By hand calculation, all of it gives 86 mm/s, and six-step operation gives 95 mm/s. Neither is enough alone.

Field weakening is the choice that changes only software.

## The model

![Diagram of the actuator model](media/actuator_diagram.svg)

`ElectromechanicalActuator` connects these parts:

- `AircraftSupply`: ideal DC source with a voltage sag.
- `CurrentControlledPMSM` from [ElectricDriveComponents](https://github.com/DyadLang/ElectricDriveComponents): permanent-magnet motor in d/q coordinates, averaged inverter and a 20 kHz current controller.
- `LeadScrewDriveTrain`, also from that library: 5:1 gearbox and 5 mm lead ball screw, with friction for 90 % efficiency at 20 kN.
- `ControlSurface`: surface inertia, 0.1 m horn and a flexible attachment.
- `ActuatorController`: 5 Hz position loop, 40 Hz speed loop and field weakening, sampled at 2 kHz.

The controller has three interchangeable forms: sampled Dyad blocks, the generated C, and a continuous twin for stability margins.

## Run it

ElectricDriveComponents isn't registered yet. Keep a copy of it next to this folder. You need Dyad 3.6.0 and the add-ons `DiscreteComponents` and `DyadControlSystems`.

```julia
using FlightControlActuator
RatedTransient()                          # 270 V
SagTransient()                            # sag to 200 V
SagTransient(field_weakening = true)      # recovered
SagTransient(V_drop = 50)                 # a smaller sag
SupplyReturnsTransient()                  # the supply comes back at 0.8 s
FluxErrorTransient()                      # the motor has 5 % more flux than the controller assumes
PositionLoopMargins(V_nominal = 250)      # stability margins
```

The first run compiles the model and takes a few minutes. Later runs take about 10 seconds. [by-hand.md](by-hand.md) builds the main result step by step.

## Stability margins

From the continuous twin, linearized at a steady 100 mm/s against 20 kN, where no limit is active.

| Loop | Phase margin | Gain margin |
|---|---|---|
| Position | 88° | 27.7 dB |
| Speed, position loop open | 64° | 16.4 dB |

The supply voltage doesn't change these margins. The model assumes that the inverter delivers exactly the commanded voltage while it is below the limit, as if it corrected perfectly for the DC voltage. A real inverter does this less well. These margins don't describe the 200 V case, where the limit is active. Judge that case from the time response.

For a 5° surface step, the sampled controller and the twin end within 0.001° of each other. The surface stops at 4.87°, because the attachment flexes under the aerodynamic load.

## Generated C

`c/` holds the outer controller as C, generated from the Dyad component `OuterController`. After you change the controller, regenerate it:

```
julia +dyad-3.6.0 --project=. scripts/generate_c.jl
```

`RecoveredGeneratedCTransient` compiles the C and runs it inside the actuator model, once per 0.5 ms tick. It needs a C compiler (`cc`, or the one in `CC`). The 20 kHz current controller isn't exported.

## What was checked

| Result | Checked against |
|---|---|
| Rate at 200 V: 81.7 mm/s | Hand calculation from the d/q equations: 81.7 mm/s |
| d-axis current for recovery: −21.5 A | Hand calculation from the d/q equations: −21.5 A |
| Highest torque inside both limits | Grid search, in the ElectricDriveComponents tests |
| Motor equations | Another open-source simulator, in the ElectricDriveComponents tests |
| Energy over the stroke | Supply energy equals load, loss and stored energy within 10⁻⁶ % |
| Actuator size | NASA flight-test report, below. Same voltage and stroke, with a third of its maximum load |

The hand calculations use the same d/q equations as the model, solved separately. They check the implementation, not the equations or real hardware, and we found no public measurement of an actuator during a supply sag.

**If the controller has the wrong motor data.** With 5 % more magnet flux than the controller assumes, the rate at 200 V still holds at 100.0 mm/s. The current controller then works at the voltage limit, and copper loss rises to 221 W.

**One criterion isn't met as written.** The voltage command should never exceed the inverter limit. When the supply falls 70 V in 1 ms, the controller still uses a voltage sample from before the fall, so the command passes the limit by 3.5 % for less than 1 ms. The inverter clips it, and the motor voltage never exceeds the limit. In the same moment, without field weakening, the motor brakes and its current peaks at 40.02 A, just over its 40 A rating.

## Left out

PWM ripple, inverter losses, iron loss, supply impedance, motor heating, backlash, magnetic saturation, redundancy and failure monitoring. The horn is linear, so rod travel over horn radius is the surface angle, also at 30°. Two of these matter for the sag:

- The supply is ideal, so the sag doesn't deepen when field weakening draws more current (12.0 A instead of 8.4 A at 270 V). It also accepts current back while the motor brakes, up to 30 A for about 1 ms when the sag starts without field weakening. A real aircraft supply may not, and would need a braking resistor.
- Field weakening heats the motor. The sag is an abnormal case, limited to 7 s, and the model has no thermal limit.

## Parameters

| Parameter | Value | Source |
|---|---|---|
| Supply | 270 V, 250–280 V in steady state | MIL-STD-704F |
| Sag | 200 V for less than 7 s | Design choice inside the abnormal limits of MIL-STD-704F. It isn't a normal transient |
| Load and rate | 20 kN at 100 mm/s | Design choice |
| Stroke | 105 mm, −30° to +30° at the surface | NASA report, about 4.125 in |
| Motor | 4 pole pairs, 0.2 Ω, 0.5 mH, 0.052 Wb, 2×10⁻⁴ kg·m², 40 A peak | Design choice |
| Largest current reference | 35 A | 12.5 % below the rating, for overshoot |
| Surface | 3 kg·m², 0.1 m horn, 2×10⁷ N/m attachment | Design choice |

## Tests and saved runs

`TEST_GROUP=Stroke`, `Code`, `Loops` or `Generated` selects one group of tests, and the groups can run at the same time. `scripts/save_runs.jl` saves the runs, `scripts/run_record.py` checks them against the acceptance numbers, and `scripts/plot_runs.py` draws the plot above.

## References

- Jensen, Jenney, Raymond and Dawson, *Flight Test Experience with an Electromechanical Actuator on the F-18 Systems Research Aircraft*, NASA, [NTRS 20010039533](https://ntrs.nasa.gov/citations/20010039533). Used only to check that the sizes are realistic.
- MIL-STD-704F, *Aircraft Electric Power Characteristics*.
