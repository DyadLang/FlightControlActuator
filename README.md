# FlightControlActuatorDemo

<!-- story:start sources=958c1c65242c body=e5502b14282e - generated from deck/deck.json; edit that and build the deck again -->
**Supply Stability Analysis of an Electric Spoiler Actuator.** System simulation of the 270 V supply, input filter, motor drive, ball screw and spoiler.

## Problem

A spoiler is a panel on the top of an aircraft wing. An electric motor turns a screw that opens and closes the panel. The spoiler helps to control roll and to decrease lift.

The motor drive takes constant power. When its input voltage (the link voltage) decreases, its current increases. This decreases the damping of the filter between the aircraft supply (the bus) and the drive.

**Requirement:** Apart from transients below 10 ms, the link voltage must stay within 6 V of the bus, also with twice the filter inductance. In a sag to 200 V, the ram must move at 55 mm/s or more.

## Model

Bus, input filter, motor drive, ball screw and spoiler, with published parameters.

![Spoiler actuator with the published filter](media/diagrams/SpoilerActuator.png)

## Result

**A damping branch and a voltage filter keep the link voltage stable.**

![Link voltage against time](media/readme-result.svg)

| Result | Value |
|---|---|
| Largest deviation during the acceleration, with twice the filter inductance. Published filter: 173 V | 5.8 V |
| Largest deviation late in the sag, with twice the filter inductance | 2.9 V |
| Lowest ram rate in the sag. Without field weakening: 44 mm/s | 55 mm/s |

Short transients reach 19 V from the bus for 2.8 ms. The damping branch of 100 µF has four times the original capacitance of the spoiler actuator. In the sag, the motor copper loss increases from 42 W to 183 W. The rate assumes five pole pairs. With four, the rate is 52 mm/s. The model does not include switching ripple or temperature.

**Limits:** The filter mainly sets the frequency of the test. The simulated amplitude is larger. Two tests with a stabilizing control do not agree. No measured data for the link voltage of the actuator.

**Technical notes:** [`docs/notes.md`](docs/notes.md) discusses the model, the decisions behind it and what we learned.
<!-- story:end -->

## Run it

You need Dyad 3.6.0 and a C compiler for the generated controller code. `Pkg.instantiate()` installs
the libraries from the JuliaHub package server.

```julia
using FlightControlActuatorDemo.Examples
# The published filter at 270 V
SpoilerActuatorTransient()
# More resistance in series
SpoilerActuatorTransient(R_damping = 0.65)
# A slow voltage measurement in the drive
SpoilerActuatorTransient(w_voltage = 600)
# The damping branch
SpoilerActuatorDampedFilterTransient()
# The recommended design in a sag to 200 V
SpoilerActuatorSagTransient()
# Without field weakening
SpoilerActuatorSagTransient(field_weakening = false, flux_assumed = 1.0, stop = 1.0)
# A smaller branch, twice the inductance
SpoilerActuatorSagTransient(L_filter = 600e-6, C_branch = 75e-6)
# The same, without the voltage filter
SpoilerActuatorSagTransient(L_filter = 600e-6, C_branch = 75e-6, w_weakening = 1e6)
# The controller as generated C
SpoilerActuatorGeneratedCTransient()
# The published simulation
PublishedActuatorTransient()
# The published laboratory test
DriveTestRigTransient()
```

The first run in a session compiles the model and takes a few minutes.

## Files

- [`docs/notes.md`](docs/notes.md): technical discussion and next steps
- [`docs/reference.md`](docs/reference.md): detailed results, model parts and tests
- [`data/SOURCES.md`](data/SOURCES.md): published data, conversions and their limits
- `deck/deck.html`: interactive slides. Download the file and open it in a browser
- [`deck/deck.pdf`](deck/deck.pdf): PDF copy of the slides
- [`runs/run_record.json`](runs/run_record.json): saved runs behind each number
