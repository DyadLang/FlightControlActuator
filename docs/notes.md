# Technical notes: ram rate of an electric actuator during a voltage sag

The numbers come from the saved runs in `runs/`, unless the text names another source. Run names are in `code style`.

## Why the ram rate is the critical variable

A permanent-magnet motor needs a voltage that increases with speed. In the steady state, with field weakening off, the phase voltages are

```
v_d = -ω L i_q
v_q = R i_q + ω ψ
```

where ω is the electrical speed, R and L are the phase resistance and inductance, i_q is the torque current and ψ is the magnet flux linkage. The controller uses at most `0.95 · V_dc / √3` of the inverter. The load of 20 kN sets i_q to 11.4 A, almost independently of speed.

At 100 mm/s, the motor turns at 628 rad/s and ω is 2513 rad/s. These equations then give 90.3 % voltage use at 270 V, the same as the run `rated`. At 200 V, the voltage limit is reached at 81.7 mm/s, the same as the run `sag`. So one equation predicts the steady result, and the simulation adds the transient, the current peaks and the effect of the controller.

Two other variables are possible. The distance behind the command also increases during the sag, but no requirement gives a limit for it. The peak current has a clear limit of 40 A, but it stays below that limit at 200 V.

## Model decisions

- **Averaged inverter.** The question concerns the available voltage, not the current ripple. An averaged inverter with a voltage limit is sufficient, and it leaves out the switching.
- **Sampled controller.** The current controller runs at 20 kHz and the outer loops at 2 kHz. Sampling matters here, because the limit changes in 1 ms.
- **Flexible attachment.** The attachment of the ram has a stiffness of 2×10⁷ N/m. The load of 20 kN bends it by 1 mm, or 0.57° at the surface. The surface therefore stops at 29.5° instead of 30°. This is not a control error.
- **Linear horn.** Ram travel divided by horn radius is the surface angle. A real crank would differ by about 1.6° at 30°.

The motor flux of 0.052 Wb is a design choice that just meets the rate at 250 V. A loss of rate at 200 V is therefore expected. A motor with more voltage reserve would not show the problem.

## Two corrections with different costs

**Field weakening** adds a negative d-axis current. It decreases v_q by ω L |i_d|. The rate returns to 100 mm/s with −21.5 A, but the current heats the winding. The copper loss is `1.5 R (i_d² + i_q²)`, or 178 W instead of 39 W.

**A winding with fewer turns** keeps the copper volume. With N times the turns, the flux is proportional to N, and the resistance and inductance to N². The current for the same torque is proportional to 1/N, so the copper loss stays the same. With 0.8 times the turns, voltage use at 200 V is 97.5 % and the loss is 39 W (`winding_0_8`).

It is easy to conclude that the new winding is always better. But without field weakening in either motor, it needs 25 % more current for the same torque, also in normal operation. At the 40 A rating of the inverter, it gives 20 % less torque.

## What surprised us

- **The first milliseconds are different from the steady state.** The controller uses a voltage sample from before the fall. The voltage command is then 3.5 % above the limit for less than 1 ms. Our criterion was no excess at all, so this result does not meet it. The inverter clips the command.
- **Field weakening recovers the steady rate, not every instant.** The rate decreases to 95.9 mm/s at the start of the sag (`recovered`). The new winding has no such decrease.
- **Without field weakening, a deep sag is a current problem.** At 180 V, the current peak is 49.7 A, above the 40 A rating. A real drive would probably trip before the low rate matters. The peak depends on the time in which the supply falls, here 1 ms.
- **The limit moves to another quantity.** With field weakening, the rate is constant down to 180 V. At 170 V, the 35 A limit of the current reference is active and the rate is 97.4 mm/s.

## Sensitivity to the motor data

Field weakening is calculated from the motor data, with no feedback from the voltage. With 5 % more flux than the controller assumes, the rate at 200 V is still 100 mm/s, but all of the voltage is in use and the loss is 221 W (`flux_error`). At 180 V, the same error decreases the rate to 94.4 mm/s. This is the weakest part of the control design.

## Numerical detail

The solver tolerances are 10⁻⁶, and the output interval is 1 ms. The energy balance closes within 10⁻⁴ of the supplied energy in the main runs. The stability margins come from a continuous equivalent of the sampled controller. During a 5° step, the two versions differ by up to 0.2°, and they end within 0.001° of each other. The margins apply only when no limit is active, so they do not describe the 200 V case.

## Verification

The dimensions are realistic in comparison with a NASA flight-test report (NTRS 20010039533). MIL-STD-704F gives the supply limits. We found no public measurement of an actuator during a voltage sag, so the 81.7 mm/s has no experimental confirmation.

## To change the model

The rate at a given supply depends mainly on the flux, the gear ratio and the screw lead, because they set ω ψ. The load has a smaller effect. Use the model down to 200 V without field weakening and down to 170 V with it. Without field weakening, the current peak reaches the 40 A rating at 190 V. With it, the peak passes the rating at 150 V, but the rate is already lower than 100 mm/s at 170 V.

## Next steps

None of these steps is done.

1. **Add the supply impedance and the inverter capacitor.** With field weakening, the supply current is 12.0 A at 200 V, against 8.4 A at 270 V. This step shows how much deeper the actuator makes the sag. It needs the resistance and inductance of the feeder.
2. **Add a voltage feedback loop to the field weakening.** At 180 V with 5 % more flux, the rate is now 94.4 mm/s. This step shows if feedback can recover it before the 35 A reference limit. It needs only a controller change.
3. **Add the winding and magnet temperature.** It would show how long the 178 W is acceptable, and if the negative d-axis current can damage a hot magnet. It needs the thermal resistances and the demagnetization limit of the magnet.
