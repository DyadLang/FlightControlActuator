# FlightControlActuator

A 270 V electromechanical actuator for a flight-control surface, in [Dyad](https://juliahub.com/products/dyad). One model holds the motor, inverter, mechanics and controller. It answers one design question: **does the actuator still meet its rate when the supply voltage sags, and what does it cost to recover it?**

![Supply, ram rate, voltage use and motor currents for three runs](media/sag_comparison.svg)

| Case (20 kN load, 100 mm/s command) | Steady rate | Voltage use | d-axis / q-axis current | Copper loss |
|---|---|---|---|---|
| 270 V | 100.0 mm/s | 90 % | 0 / 11.4 A | 39 W |
| 250 V, lowest normal supply | 100.0 mm/s | 98 % | 0 / 11.4 A | 39 W |
| Sag to 200 V | **81.7 mm/s** | 100 % | 0 / 11.3 A | 38 W |
| Sag to 200 V, field weakening on | **100.0 mm/s** | 98 % | −21.5 / 11.4 A | 178 W |

At 200 V the inverter runs out of voltage and the actuator slows down. Field weakening is one parameter. It brings the rate back for about 4.6 times the copper loss. The C code generated from the same controller then flies the same sag, and the surface angle differs by less than 10⁻⁶ degrees.

The rate is read at 0.9 s, 0.4 s after the sag starts. All numbers come from `runs/run_record.json`.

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
PositionLoopMargins(V_nominal = 250)      # stability margins
```

The first run compiles the model and takes a few minutes. Later runs take about 10 seconds. [by-hand.md](by-hand.md) builds the main result step by step.

## Stability margins

From the continuous twin, linearized at a steady 100 mm/s against 20 kN, where no limit is active.

| Loop | Supply | Phase margin | Gain margin |
|---|---|---|---|
| Position | 250, 270 and 280 V | 88° | 27.7 dB |
| Speed, position loop open | 250, 270 and 280 V | 64° | 16.4 dB |

The margins are the same at all three voltages because the current controller divides by the measured voltage. Below the voltage limit, the supply doesn't change the loop. These margins don't describe the 200 V case, where the limit is active. Judge that case from the time response.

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
| d-axis current for recovery: −21.5 A | Hand calculation: about −21.5 A |
| Motor equations | Another open-source simulator, in the ElectricDriveComponents tests |
| Energy over the stroke | Supply energy equals load, loss and stored energy within 10⁻⁶ % |
| Actuator size | NASA flight-test report, below. Same voltage and stroke, with a third of its maximum load |

The hand calculations check the implementation. They don't check real hardware, and we found no public measurement of an actuator during a supply sag.

**One criterion isn't met as written.** The voltage command should never exceed the inverter limit. When the supply falls 70 V in 1 ms, the controller still uses a voltage sample from before the fall, so the command passes the limit by 3.5 % for less than 1 ms. The inverter clips it, and the motor voltage never exceeds the limit. In the same moment, without field weakening, the motor brakes and its current peaks at 40.4 A, just over its 40 A rating.

## Left out

PWM ripple, supply impedance, motor heating, backlash, magnetic saturation, redundancy and failure monitoring. Two of these matter for the sag:

- The supply is ideal, so the sag doesn't deepen when field weakening draws more current.
- Field weakening heats the motor. The sag is an abnormal case, limited to 7 s, and the model has no thermal limit.

## Parameters

| Parameter | Value | Source |
|---|---|---|
| Supply | 270 V, 250–280 V in steady state | MIL-STD-704F |
| Sag | 200 V for less than 7 s | Design choice inside the abnormal limits of MIL-STD-704F. It isn't a normal transient |
| Load and rate | 20 kN at 100 mm/s | Design choice |
| Stroke | 105 mm | NASA report, about 4.125 in |
| Motor | 4 pole pairs, 0.2 Ω, 0.5 mH, 0.052 Wb, 2×10⁻⁴ kg·m², 40 A peak | Design choice |
| Largest current reference | 35 A | 12.5 % below the rating, for overshoot |
| Surface | 3 kg·m², 0.1 m horn, 2×10⁷ N/m attachment | Design choice |

## Tests and saved runs

`TEST_GROUP=Stroke`, `Code`, `Loops` or `Generated` selects one group of tests, and the groups can run at the same time. `scripts/save_runs.jl` saves the runs, `scripts/run_record.py` checks them against the acceptance numbers, and `scripts/plot_runs.py` draws the plot above.

## References

- Jensen, Jenney, Raymond and Dawson, *Flight Test Experience with an Electromechanical Actuator on the F-18 Systems Research Aircraft*, NASA, [NTRS 20010039533](https://ntrs.nasa.gov/citations/20010039533). Used only to check that the sizes are realistic.
- MIL-STD-704F, *Aircraft Electric Power Characteristics*.
