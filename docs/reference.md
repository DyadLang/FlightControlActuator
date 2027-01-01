# Reference data

Detailed results, model parts and tests. The [README](../README.md) gives the summary, and the [technical notes](notes.md) discuss the engineering. [`data/SOURCES.md`](../data/SOURCES.md) lists the published data and each conversion.

## Time windows

The command to close the spoiler starts at 0.05 s. The sag starts at 0.35 s.

| Window | Time | What happens |
|---|---|---|
| Acceleration | 0.05 s to 0.09 s | The motor accelerates at its current limit, at 270 V |
| Start of the sag | 0.35 s to 0.45 s | The bus falls from 270 V to 200 V in 1 ms |
| Late in the stroke | 0.55 s to 0.69 s | The air load and the drive power are highest |
| Stop of the ram | 0.69 s to 0.80 s | The speed falls to zero |

## Acceleration at 270 V

The drop is the largest average deviation over 1 ms. The ripple is the rest. The two peaks can occur at different times.

| Run | Deviation | Drop | Ripple | Peak power |
|---|---|---|---|---|
| `published` | 105.0 V | 12.5 V | 113.7 V | 4123 W |
| `slow_loop` | 11.8 V | 4.2 V | 12.5 V | 4612 W |
| `series_resistor` | 17.6 V | 13.1 V | 13.3 V | 4480 W |
| `voltage_filter` | 10.8 V | 3.9 V | 11.0 V | 4592 W |
| `damped` | 4.5 V | 3.9 V | 3.8 V | 4592 W |
| `published_2L` | 173.5 V | 33.9 V | 207.3 V | 3449 W |
| `slow_loop_2L` | 108.2 V | 20.4 V | 127.2 V | 4063 W |
| `series_resistor_2L` | 29.8 V | 14.6 V | 21.6 V | 4330 W |
| `voltage_filter_2L` | 13.1 V | 4.2 V | 12.3 V | 4592 W |
| `damped_2L` | 5.5 V | 4.2 V | 3.6 V | 4592 W |
| `published_250` | 113.8 V | 12.9 V | 123.2 V | 3614 W |
| `damped_250` | 4.8 V | 4.0 V | 4.1 V | 4293 W |
| `damped_280` | 4.3 V | 3.8 V | 3.7 V | 4592 W |
| `damped_low_C` | 4.9 V | 3.9 V | 4.2 V | 4592 W |
| `published_bus` | 118.8 V | 22.7 V | 138.8 V | 3846 W |
| `series_resistor_bus` | 18.8 V | 14.0 V | 13.5 V | 4463 W |
| `damped_bus` | 5.0 V | 4.9 V | 3.8 V | 4592 W |
| `published_resistive_bus` | 20.5 V | 7.9 V | 20.0 V | 4541 W |

## Full strokes

| Run | Deviation, late | Lowest rate, late | Peak current | Copper loss, late | Start of the sag | Stop of the ram |
|---|---|---|---|---|---|---|
| `damped` | 2.1 V | 57.2 mm/s | 22.3 A | 45 W | – | 3.1 V, 0.0 ms |
| `damped_2L` | 2.1 V | 57.2 mm/s | 22.3 A | 45 W | – | 6.6 V, 0.2 ms |
| `sag_no_weakening` | 1.9 V | 45.1 mm/s | 34.5 A | 35 W | 13.9 V, 1.9 ms | 2.8 V, 0.0 ms |
| `sag` | 2.8 V | 55.7 mm/s | 22.7 A | 183 W | 10.2 V, 1.2 ms | 4.7 V, 0.0 ms |
| `sag_flux_high` | 2.9 V | 56.2 mm/s | 22.5 A | 179 W | 11.6 V, 1.6 ms | 5.6 V, 0.0 ms |
| `sag_flux_low` | 2.8 V | 55.1 mm/s | 22.7 A | 185 W | 9.6 V, 1.0 ms | 5.3 V, 0.0 ms |
| `sag_2L` | 2.8 V | 55.7 mm/s | 22.7 A | 183 W | 17.6 V, 2.0 ms | 9.8 V, 0.5 ms |
| `sag_2L_low_C` | 2.8 V | 55.7 mm/s | 22.7 A | 183 W | 16.5 V, 2.0 ms | 10.0 V, 0.5 ms |
| `sag_2L_100uF` | 4.1 V | 55.7 mm/s | 22.7 A | 183 W | 16.6 V, 1.8 ms | 10.3 V, 0.6 ms |
| `sag_2L_small_branch` | 18.5 V | 51.7 mm/s | 22.7 A | 152 W | 16.7 V, 1.5 ms | 16.2 V, 18.3 ms |
| `sag_2L_small_no_weakening` | 1.9 V | 45.1 mm/s | 31.4 A | 35 W | 19.4 V, 3.2 ms | 3.9 V, 0.0 ms |
| `sag_published` | 35.1 V | 52.4 mm/s | 26.3 A | 151 W | 14.8 V, 2.9 ms | 36.3 V, 17.9 ms |
| `voltage_filter_sag` | 2.9 V | 55.7 mm/s | 67.1 A | 182 W | 215.1 V, 4.8 ms | 14.3 V, 0.9 ms |
| `sag_3_pole_pairs` | 2.5 V | 50.2 mm/s | 23.3 A | 186 W | 9.8 V, 36.5 ms | 4.3 V, 0.0 ms |
| `sag_4_pole_pairs` | 2.7 V | 52.8 mm/s | 23.0 A | 186 W | 9.6 V, 1.5 ms | 4.8 V, 0.0 ms |
| `sag_6_pole_pairs` | 2.9 V | 57.2 mm/s | 22.7 A | 151 W | 9.9 V, 1.2 ms | 4.5 V, 0.0 ms |
| `generated_c` | 2.8 V | 55.7 mm/s | 22.7 A | 183 W | 10.0 V, 1.1 ms | 5.0 V, 0.0 ms |

The two last columns give the largest deviation and the time outside 6 V.

## Size of the damping branch

Largest deviation with 1.5 Ω, for the acceleration at 270 V and late in the sag. `runs/branch_size.metrics.json` also has 1, 2 and 3 Ω.

| Capacitance | Acceleration | Sag | Acceleration, twice the inductance | Sag, twice the inductance |
|---|---|---|---|---|
| 25 µF | 9.1 V | 20.7 V | 11.1 V | 23.1 V |
| 40 µF | 6.0 V | 2.9 V | 8.9 V | 19.5 V |
| 50 µF | 5.0 V | 2.8 V | 7.8 V | 18.5 V |
| 75 µF | 4.7 V | 2.9 V | 5.9 V | 13.0 V |
| 100 µF | 4.6 V | 2.8 V | 5.8 V | 4.1 V |
| 125 µF | 4.5 V | 2.8 V | 5.7 V | 2.8 V |
| 150 µF | 4.5 V | 2.8 V | 5.5 V | 2.8 V |
| 200 µF | 4.4 V | 2.8 V | 5.1 V | 2.8 V |

## Parts of the model

- `AircraftSupply`: ideal DC bus with a sag.
- `InputFilter` and `DampedInputFilter`: the published filter, and the same filter with a damping branch.
- `MotorDrive`: motor, inverter, sensors and a current loop that samples every 25 µs. The controller sends duty cycles, and the inverter multiplies them by the link voltage. The motor and the current controller come from [ElectricDriveDemoComponents](https://github.com/DyadLang/ElectricDriveDemoComponents).
- `ScrewActuator`: ball screw with stiffness, drag and ram mass.
- `SpoilerSurface`: horn, attachment stiffness, panel and air load.
- `DigitalOuterController`: position loop, speed loop and field weakening, sampled every 0.5 ms.

`PartialSpoilerActuator` connects everything except the filter. `SpoilerActuator` and `SpoilerActuatorDampedFilter` add one. `SpoilerActuatorSag` is the recommended design in a sag. `PublishedActuator` and `DriveTestRig` repeat published work.

## Generated C

`c/` holds the outer controller as C, generated from the Dyad component `OuterController`. After you change the controller, regenerate it:

```
julia +dyad-3.6.0 --project=. scripts/generate_c.jl
```

`SpoilerActuatorGeneratedCTransient` compiles the C and runs it in the actuator model. The largest difference in the spoiler angle is 0.0008°. The current loop isn't exported, and the code isn't certified.

## Accuracy

The solver tolerances are 10⁻⁶. In the full strokes, the energy from the bus agrees with the work, the losses and the stored energy within 0.01 %. The controllers hold their references between samples, and the inverter is averaged, so there is no switching ripple.

Left out: bus impedance (except in the runs `*_bus`), switching ripple, inverter losses, heating, backlash, magnetic saturation and failure modes.

## Tests and saved runs

The environment variable `GROUP` selects one group of tests: `Generated`, `Link`, `Sag`, `Data` or `Code`. The groups can run at the same time. `scripts/save_runs.jl` saves the runs in groups, and `scripts/run_record.py` collects them and checks the acceptance numbers.
