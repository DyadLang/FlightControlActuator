# Build the sag result by hand

You go from a blank model to the slow-down at 200 V, then recover the rate. You need Dyad 3.6.0 and this library. No agent is needed.

## Open

1. Open this folder in Dyad Studio.
2. Create the file `dyad/MyActuator.dyad`.
3. Create a component named `MyActuator` in it.

## Add the parts

Drag each part onto the diagram, then set its name and values.

| Step | Part | Name | Values to set |
|---|---|---|---|
| 4 | `AircraftSupply` | `supply` | `V_drop = 70` |
| 5 | `ElectricalComponents.Analog.Basic.Ground` | `ground` | |
| 6 | `StrokeCommand` | `command` | `x_start = -0.0525` |
| 7 | `ActuatorController` | `controller` | `field_weakening = false` |
| 8 | `ElectricDriveComponents.CurrentControlledPMSM` | `machine` | `digital = true` |
| 9 | `RotationalComponents.Components.Fixed` | `fixed` | |
| 10 | `ElectricDriveComponents.LeadScrewDriveTrain` | `screw_drive` | `m_carriage = 5`, `d_guide = 0`, and the friction below |
| 11 | `BlockComponents.Sources.Constant` | `no_ram_force` | `k = 0` |
| 12 | `ControlSurface` | `surface` | |
| 13 | `BlockComponents.Sources.Ramp` | `load` | `height = 20e3`, `duration = 0.05`, `start_time = 0.02` |
| 14 | `TranslationalComponents.Sensors.PositionSensor` | `ram_position` | |

For step 10, set `friction_law = ElectricDriveComponents.FrictionModel.Coulomb(tau_C = 1.8, d = 0.0)`.

## Connect them

15. Connect `supply.dc_p` to `machine.dc_p`.
16. Connect `supply.dc_n` to `machine.dc_n` and `ground.g`.
17. Connect `machine.shaft` to `screw_drive.shaft`.
18. Connect `machine.housing` to `fixed.spline`.
19. Connect `no_ram_force.y` to `screw_drive.f_load`.
20. Connect `screw_drive.carriage` to `surface.rod` and `ram_position.flange`.
21. Connect `load.y` to `surface.f_load`.
22. Connect `command.x_ref` to `controller.x_ref`.
23. Connect `command.v_ref` to `controller.v_ref`.
24. Connect `ram_position.s` to `controller.x`.
25. Connect `machine.w` to `controller.w`.
26. Connect `machine.v_dc` to `controller.v_dc`.
27. Connect `controller.i_d_ref` to `machine.i_d_ref`.
28. Connect `controller.i_q_ref` to `machine.i_q_ref`.

## Set the starting point

29. Add these four lines under `relations`:

```dyad
  initial screw_drive.carriage_mass.s = -0.0525
  initial screw_drive.carriage_mass.v = 0
  initial surface.delta = -0.525
  initial surface.w = 0
```

## Run and plot

30. Add this analysis to the same file:

```dyad
analysis MySag
  extends TransientAnalysis(stop = 1.8, abstol = 1e-6, reltol = 1e-6, saveat = 1e-3)
  model = MyActuator()
end
```

31. Compile the library.
32. Run `MySag`. The first run takes a few minutes.
33. Plot `screw_drive.carriage_mass.v`. The ram slows from 0.100 to 0.082 m/s at 0.5 s.
34. Set `field_weakening = true` on `controller`.
35. Compile and run again. The ram stays at 0.100 m/s.
36. Plot `machine.motor.i_d`. It falls to about −21.5 A, which is the cost.
