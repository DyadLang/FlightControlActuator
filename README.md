# FlightControlActuatorDemo

<!-- story:start sources=f45ea7bed823 body=145ac05d5cd5 - generated from deck/deck.json; edit that and build the deck again -->
**Supply Stability Analysis of an Electric Spoiler Actuator.** System simulation of the 270 V supply, input filter, motor drive, ball screw and spoiler.

## Problem

A spoiler is a panel on the top of an aircraft wing. An electric motor turns a screw that opens and closes the panel. The spoiler helps to control roll and to decrease lift.

The motor drive takes constant power. When its input voltage (the link voltage) decreases, its current increases. The filter between the aircraft supply (the bus) and the drive then oscillates more.

**Requirement:** Apart from short transients, the link voltage must stay within 6 V of the bus, also with twice the filter inductance. In a sag to 200 V, the ram must move at 55 mm/s or more.

## Model

Bus, input filter, motor drive, ball screw and spoiler, with published parameters.

![Spoiler actuator with the published filter](media/diagrams/SpoilerActuator.png)

## Result

**A 150 µF damping branch keeps the link voltage of the spoiler actuator stable.**

![Link voltage against time](media/readme-result.svg)

| Result | Value |
|---|---|
| Largest deviation with the damping branch, compared with 105 V with the published filter | 4.5 V |
| Largest deviation with twice the filter inductance | 5.5 V |
| Lowest ram rate at 200 V with field weakening, compared with 45 mm/s without it | 56 mm/s |

The deviation is more than 6 V for up to 2.05 ms when the bus voltage falls or the ram stops. The branch needs six times the original filter capacitance. In the sag, field weakening restores the rate, but the motor copper loss increases from 35 W to 183 W. This rate assumes five pole pairs. The model does not include switching ripple or temperature.

**Limits:** We did not adjust parameters. The simulated oscillation is larger. The laboratory test has a much lower frequency than the actuator. No measured data for the link voltage of the actuator.

**Technical notes:** [`docs/notes.md`](docs/notes.md) discusses the model, the decisions behind it and what we learned.
<!-- story:end -->

## Run it

You need Dyad 3.6.0 and a C compiler for the generated controller code. `Pkg.instantiate()` installs
the libraries from the JuliaHub package server.

```julia
using FlightControlActuatorDemo.Examples
SpoilerActuatorTransient()                            # the published filter at 270 V
SpoilerActuatorTransient(R_damping = 0.65)            # more resistance in series
SpoilerActuatorTransient(w_voltage = 600)             # a filter on the measured link voltage
SpoilerActuatorDampedFilterTransient()                # the damping branch
SpoilerActuatorSagTransient()                         # the recommended design in a sag to 200 V
SpoilerActuatorSagTransient(L_filter = 600e-6)        # twice the filter inductance
SpoilerActuatorSagTransient(field_weakening = false)  # without field weakening
SpoilerActuatorGeneratedCTransient()                  # the controller as generated C
PublishedActuatorTransient()                          # the published simulation
DriveTestRigTransient()                               # the published laboratory test
```

The first run in a session compiles the model and takes a few minutes.

## Files

- [`docs/notes.md`](docs/notes.md): technical discussion and next steps
- [`docs/reference.md`](docs/reference.md): detailed results, model parts and tests
- [`data/SOURCES.md`](data/SOURCES.md): published data, conversions and their limits
- `deck/deck.html`: interactive slides. Download the file and open it in a browser
- [`deck/deck.pdf`](deck/deck.pdf): PDF copy of the slides
- [`runs/run_record.json`](runs/run_record.json): saved runs behind each number
