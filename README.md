# FlightControlActuatorDemo

<!-- story:start sources=de8a8dd67ffc body=f99990f0320e - generated from deck/deck.json; edit that and build the deck again -->
**Supply Voltage Sag Analysis of a Flight-Control Actuator.** System simulation of the supply, motor, controller, screw drive and control surface.

## Problem

The motor voltage must increase with the ram speed (the ram rate). At 100 mm/s with a 20 kN load, the motor needs more than 200 V can give. During this decrease in supply voltage (a voltage sag), the ram rate of the flight-control actuator falls to 82 mm/s.

**Requirement:** The steady ram rate must be 100 mm/s with a 20 kN load after the supply voltage decreases from 270 V to 200 V.

## Model

A 270 V supply feeds a permanent-magnet motor. The motor drives a control surface through a gear and a screw. The controller contains position, speed and current loops.

![The actuator model](media/diagrams/ElectromechanicalActuator.png)

## Result

**Field weakening or a new winding keeps the steady ram rate of 100 mm/s at a 200 V supply.**

![Ram rate against time](media/readme-result.svg)

| Result | Value |
|---|---|
| Steady ram rate at 200 V with the original design | 82 mm/s |
| Copper loss at 100 mm/s with field weakening | 178 W |
| Copper loss at 100 mm/s with 0.8 times the winding turns | 39 W |

With the original actuator, the rate decreases during the voltage sag with a 20 kN load. Field weakening keeps the motor but increases the motor loss. The new winding needs 25 % more current for the same torque. The model does not calculate the motor temperature.

**Limits:** No measured data for a voltage sag. The motor data are examples. With 5 % more magnet flux than the controller data, the rate at 180 V is 94 mm/s.

**Technical notes:** [`docs/notes.md`](docs/notes.md) discusses the model, the decisions behind it and what we learned.
<!-- story:end -->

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

## Files

- [`docs/notes.md`](docs/notes.md): technical discussion and next steps
- [`docs/reference.md`](docs/reference.md): detailed results, parameters, model parts and sources
- `deck/deck.html`: interactive slides. Download the file and open it in a browser
- [`deck/deck.pdf`](deck/deck.pdf): PDF copy of the slides
- [`runs/run_record.json`](runs/run_record.json): saved runs behind each number
