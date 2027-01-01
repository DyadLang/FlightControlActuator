# Reference data

Detailed results, model parts and tests. The [README](../README.md) gives the summary, and the [technical notes](notes.md) discuss the engineering. [`data/SOURCES.md`](../data/SOURCES.md) lists the published data and each conversion.

## Time windows

The command to close the spoiler starts at 0.05 s. The sag starts at 0.35 s, unless the name of the run gives another time.

| Window | Time | What happens |
|---|---|---|
| Acceleration | 0.05 s to 0.09 s | The motor accelerates at its current limit, at 270 V |
| Start of the sag | 0.35 s to 0.45 s | The bus falls from 270 V to 200 V in 1 ms |
| Late in the stroke | 0.55 s until the ram slows down, at about 0.70 s | The air load and the drive power are highest |

The lowest rate covers the time from 0.09 s until the ram slows down. The longest time outside 6 V covers the whole run. A transient ends after 5 ms within the limit, so an oscillation counts as one long transient.

## Acceleration at 270 V

The drop is the largest average deviation over 1 ms. The ripple is the rest. The two peaks can occur at different times.

| Run | Deviation | Drop | Ripple | Peak power |
|---|---|---|---|---|
| `published` | 105.0 V | 12.5 V | 113.7 V | 4123 W |
| `slow_loop` | 11.8 V | 4.2 V | 12.5 V | 4612 W |
| `series_resistor` | 17.6 V | 13.1 V | 13.3 V | 4480 W |
| `voltage_filter` | 10.8 V | 3.9 V | 11.0 V | 4592 W |
| `voltage_filter_fast` | 10.8 V | 3.9 V | 10.9 V | 4592 W |
| `damped` | 4.6 V | 3.9 V | 4.0 V | 4592 W |
| `published_2L` | 173.5 V | 33.9 V | 207.3 V | 3449 W |
| `slow_loop_2L` | 108.2 V | 20.4 V | 127.2 V | 4063 W |
| `series_resistor_2L` | 29.8 V | 14.6 V | 21.6 V | 4330 W |
| `voltage_filter_2L` | 13.1 V | 4.2 V | 12.3 V | 4592 W |
| `damped_2L` | 5.8 V | 4.2 V | 3.7 V | 4592 W |
| `published_250` | 113.8 V | 12.9 V | 123.2 V | 3614 W |
| `damped_250` | 4.9 V | 4.0 V | 4.3 V | 4293 W |
| `damped_280` | 4.4 V | 3.8 V | 3.8 V | 4592 W |
| `damped_low_C` | 5.1 V | 3.9 V | 4.5 V | 4592 W |
| `published_bus` | 118.8 V | 22.7 V | 138.8 V | 3846 W |
| `series_resistor_bus` | 18.8 V | 14.0 V | 13.5 V | 4463 W |
| `damped_bus` | 5.0 V | 4.9 V | 3.9 V | 4592 W |
| `published_resistive_bus` | 20.5 V | 7.9 V | 20.0 V | 4541 W |

## Full strokes

| Run | Largest deviation | Longest time outside 6 V | Deviation, late | Lowest rate | Peak current | Copper loss, late |
|---|---|---|---|---|---|---|
| `damped` | 4.6 V | 0.0 ms | 2.1 V | 55.9 mm/s | 22.3 A | 46 W |
| `damped_2L` | 6.9 V | 0.2 ms | 2.1 V | 55.9 mm/s | 22.3 A | 46 W |
| `sag_no_weakening` | 14.1 V | 1.9 ms | 2.2 V | 43.7 mm/s | 34.1 A | 42 W |
| `sag` | 9.0 V | 1.8 ms | 3.0 V | 55.9 mm/s | 22.5 A | 171 W |
| `sag_2L` | 18.9 V | 3.4 ms | 3.0 V | 55.9 mm/s | 22.5 A | 171 W |
| `sag_2L_low_C` | 17.4 V | 3.3 ms | 3.0 V | 55.9 mm/s | 22.5 A | 171 W |
| `sag_2L_50uF` | 15.7 V | 4.5 ms | 3.0 V | 55.9 mm/s | 22.5 A | 171 W |
| `sag_at_60ms` | 24.1 V | 5.8 ms | 3.0 V | 56.4 mm/s | 22.7 A | 171 W |
| `sag_at_100ms` | 18.7 V | 2.2 ms | 3.0 V | 55.1 mm/s | 22.5 A | 171 W |
| `sag_at_600ms` | 19.7 V | 3.1 ms | – | 55.6 mm/s | 22.5 A | 132 W |
| `sag_at_690ms` | 17.3 V | 3.1 ms | – | 55.1 mm/s | 22.5 A | 55 W |
| `sag_250V_at_100ms` | 14.3 V | 2.2 ms | 3.0 V | 55.4 mm/s | 22.7 A | 171 W |
| `sag_250V_at_690ms` | 12.2 V | 1.9 ms | – | 55.9 mm/s | 22.7 A | 59 W |
| `sag_280V_at_100ms` | 19.3 V | 2.3 ms | 3.0 V | 55.1 mm/s | 22.3 A | 171 W |
| `sag_280V_at_690ms` | 18.0 V | 3.4 ms | – | 54.8 mm/s | 22.3 A | 54 W |
| `fast_sag_at_690ms` | 55.0 V | 2.8 ms | – | 54.7 mm/s | 22.5 A | 55 W |
| `flux_1_percent_high` | 10.8 V | 2.0 ms | 3.0 V | 54.8 mm/s | 22.3 A | 170 W |
| `flux_2_percent_high` | 11.8 V | 2.1 ms | 3.0 V | 54.6 mm/s | 22.5 A | 169 W |
| `flux_high_at_100ms` | 19.6 V | 3.0 ms | 3.0 V | 53.3 mm/s | 23.7 A | 167 W |
| `flux_low_at_100ms` | 14.6 V | 1.9 ms | 2.9 V | 55.7 mm/s | 22.4 A | 177 W |
| `flux_low_at_690ms` | 14.6 V | 1.9 ms | – | 55.4 mm/s | 22.4 A | 60 W |
| `sag_3_pole_pairs` | 9.0 V | 1.4 ms | 2.7 V | 50.8 mm/s | 22.6 A | 186 W |
| `sag_4_pole_pairs` | 9.0 V | 1.6 ms | 2.8 V | 53.7 mm/s | 22.3 A | 186 W |
| `sag_6_pole_pairs` | 9.0 V | 1.8 ms | 3.0 V | 55.9 mm/s | 22.6 A | 139 W |
| `worst_3_pole_pairs` | 18.6 V | 115.5 ms | 2.7 V | 50.8 mm/s | 23.4 A | 186 W |
| `worst_4_pole_pairs` | 12.9 V | 2.2 ms | 2.8 V | 53.7 mm/s | 22.3 A | 186 W |
| `worst_6_pole_pairs` | 17.0 V | 3.5 ms | 3.0 V | 55.9 mm/s | 22.6 A | 139 W |
| `generated_c` | 9.0 V | 1.8 ms | 3.0 V | 55.9 mm/s | 22.5 A | 171 W |
| `cause_270V` | 6.6 V | 0.1 ms | 2.1 V | 55.9 mm/s | 22.5 A | 46 W |
| `cause_unfiltered` | 17.7 V | 17.9 ms | 10.7 V | 55.5 mm/s | 23.0 A | 170 W |
| `cause_no_weakening` | 17.1 V | 1.8 ms | 2.2 V | 43.7 mm/s | 26.8 A | 42 W |
| `cause_filtered` | 17.7 V | 3.3 ms | 3.0 V | 55.9 mm/s | 22.5 A | 171 W |
| `cause_slow_filter` | 17.1 V | 4.5 ms | 3.0 V | 52.6 mm/s | 22.9 A | 171 W |
| `one_speed_at_100ms` | 17.9 V | 2.5 ms | 3.0 V | 54.7 mm/s | 22.5 A | 171 W |
| `fast_filter_4_pole_pairs` | 16.2 V | 366.8 ms | 11.1 V | 53.5 mm/s | 22.9 A | 179 W |
| `sag_2L_low_C_unfiltered` | 17.4 V | 17.9 ms | 10.3 V | 55.7 mm/s | 23.0 A | 170 W |
| `unfiltered_4_pole_pairs` | 15.5 V | 298.9 ms | 8.4 V | 53.7 mm/s | 23.1 A | 184 W |
| `sag_published` | 104.9 V | 240.1 ms | 34.1 V | 52.9 mm/s | 26.3 A | 154 W |
| `voltage_filter_sag` | 197.8 V | 7.0 ms | 3.0 V | 38.3 mm/s | 67.4 A | 171 W |
| `voltage_filter_fast_sag` | 48.0 V | 3.4 ms | 3.0 V | 52.7 mm/s | 33.0 A | 171 W |

`cause_*` have twice the inductance and a 75 µF branch. `worst_*`, `sag_at_*` and `one_speed_*` have twice the inductance and capacitors 20 % low. `sag_250V_*`, `sag_280V_*`, `fast_sag_*`, `flux_high_*` and `flux_low_*` have twice the inductance. The flux is 5 % high or low, unless the name gives another value. In `fast_sag_*`, the bus falls in 0.2 ms instead of 1 ms. `runs/run_record.json` lists the inputs of each run.

## Size of the damping branch

Largest deviation with 1.5 Ω, for the acceleration at 270 V and late in the sag. The run `branch_size` in `runs/run_record.json` also has 1, 2 and 3 Ω.

| Capacitance | Acceleration | Acceleration, twice the inductance | Sag, twice the inductance | Sag, twice the inductance, no voltage filter |
|---|---|---|---|---|
| 25 µF | 9.3 V | 11.3 V | 30.3 V | 19.0 V |
| 40 µF | 6.2 V | 9.1 V | 39.3 V | 17.3 V |
| 50 µF | 5.0 V | 7.9 V | 3.0 V | 14.6 V |
| 75 µF | 4.4 V | 6.0 V | 3.0 V | 10.7 V |
| 100 µF | 4.3 V | 5.6 V | 3.0 V | 3.0 V |
| 125 µF | 4.3 V | 5.6 V | 3.0 V | 3.0 V |
| 150 µF | 4.2 V | 5.4 V | 3.0 V | 3.0 V |
| 200 µF | 4.2 V | 5.0 V | 3.0 V | 3.0 V |

## Parts of the model

- `AircraftSupply`: ideal DC bus with a sag.
- `InputFilter` and `DampedInputFilter`: the published filter, and the same filter with a damping branch.
- `MotorDrive`: motor, inverter, sensors and a current loop that samples every 25 µs. The controller sends duty cycles, and the inverter multiplies them by the link voltage. The motor and the current controller come from [ElectricDriveDemoComponents](https://github.com/DyadLang/ElectricDriveDemoComponents).
- `ScrewActuator`: ball screw with stiffness, drag and ram mass.
- `SpoilerSurface`: horn, attachment stiffness, panel and air load.
- `DigitalOuterController`: position loop, speed loop and field weakening, sampled every 0.5 ms. Field weakening reads the link voltage through a `VoltageFilter`, which follows a falling voltage at once and a rising voltage at 1000 rad/s.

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

The environment variable `GROUP` selects one group of tests: `Generated`, `Link`, `Sag`, `Corners`, `Data` or `Code`. The groups can run at the same time. `scripts/save_runs.jl` saves the runs in groups, and `scripts/run_record.py` collects them and checks the acceptance numbers.
