module StrokeTests

import FlightControlActuatorDemo as FCA
using FlightControlActuatorDemo.Examples
using Test
using DyadInterface: symbolic_container
using SciMLBase: successful_retcode

# Acceptance numbers, set before any run. The steady rate is read 0.7 s after the move
# starts. These hand calculations solve the same d/q equations as the model, but separately.
const POLES, RS, LS, PSI = 4, 0.2, 0.5e-3, 0.052
const SCREW = 2pi * 5 / 0.005    # motor radians per metre
const I_Q = (20.0e3 * 0.005 / 2pi + 1.8) / 5 / (1.5POLES * PSI)

voltage(w, i_d, i_q) =
    hypot(RS * i_d - POLES * w * LS * i_q, RS * i_q + POLES * w * (LS * i_d + PSI))

"""
    solve_for(f, lo, hi)

Find the zero of an increasing function by bisection.
"""
function solve_for(f, lo, hi)
    for _ in 1:60
        mid = (lo + hi) / 2
        f(mid) < 0 ? (lo = mid) : (hi = mid)
    end
    return lo
end

"""
    rate_limit(V_dc; m = 0.95, turns = 1)

Compute the steady ram rate (mm/s) that the supply allows without field weakening.

`m` is the usable part of the linear modulation range, and `turns` is relative to the
winding of the model.
"""
function rate_limit(V_dc; m = 0.95, turns = 1)
    # Flux grows with the turns, resistance and inductance with their square
    return 1000 / SCREW *
        solve_for(w -> turns * voltage(w, 0, I_Q) - m * V_dc / sqrt(3), 0, 2000)
end

"""
    weakening_current(V_dc)

Compute the d-axis current that holds 100 mm/s with 98 % of the available voltage.
"""
weakening_current(V_dc) =
    solve_for(i -> voltage(0.1SCREW, i, I_Q) - 0.98 * 0.95V_dc / sqrt(3), -60, 0)

function check_run(r)
    m, s = symbolic_container(r), r.sol
    @test successful_retcode(s)
    # This checks the clipping in the inverter model
    @test maximum(s[m.machine.motor.v_s] ./ s[m.machine.inverter.v_max]) <= 1 + 1.0e-9
    supply, load, loss, stored =
        s(s.t[end], idxs = [m.E_supply, m.E_load, m.E_loss, m.E_stored])
    @test supply ≈ load + loss + stored rtol = 1.0e-6
    @test s[m.x_mm][end] ≈ 52.5 atol = 0.05
    @test abs(s[m.surface.delta_deg][end]) < 31
    return s(0.9, idxs = m.rate_mm_s), m, s
end

@testset "Hand calculations" begin
    @test rate_limit(250) ≈ 102.6 atol = 0.1
    @test rate_limit(200) ≈ 81.7 atol = 0.1
    @test weakening_current(200) ≈ -21.5 atol = 0.1
    # The other ways to recover the rate in the README
    @test rate_limit(200; turns = 0.8) ≈ 102.6 atol = 0.1
    @test rate_limit(200; turns = 0.82) ≈ 100 atol = 0.1
    @test rate_limit(200; m = 1.0) ≈ 86.1 atol = 0.1
    @test rate_limit(200; m = 2sqrt(3) / pi) ≈ 95.1 atol = 0.1
end

@testset "Normal supply" begin
    for r in (
            ElectromechanicalActuatorRatedTransient(),
            ElectromechanicalActuatorLowSupplyTransient(),
        )
        rate, m, s = check_run(r)
        @test rate >= 99.5
        @test maximum(s[m.machine.motor.i_s]) <= 40
        @test maximum(s[m.voltage_use]) <= 1 + 1.0e-9
        # The overshoot at the start of the move stays below the controller's 110 mm/s speed
        # limit
        @test maximum(s[m.rate_mm_s]) < 110
        @test maximum(s[m.lag_mm]) < 1
    end
end

@testset "Sag to 200 V" begin
    rate, m, s = check_run(ElectromechanicalActuatorSagTransient())
    @test rate ≈ 82 atol = 3
    @test rate ≈ rate_limit(200) atol = 0.2
    # With no field weakening, the back-EMF exceeds the voltage that is left, and the motor
    # brakes
    @test maximum(s[m.machine.motor.i_s]) <= 40
    copper = s(0.9, idxs = m.machine.motor.P_cu)

    rate, m, s = check_run(ElectromechanicalActuatorRecoveredTransient())
    @test rate >= 98
    @test maximum(s[m.machine.motor.i_s]) <= 40
    @test s(0.9, idxs = m.machine.motor.i_d) ≈ weakening_current(200) atol = 0.2
    @test 3.5 < s(0.9, idxs = m.machine.motor.P_cu) / copper < 5
    # The command uses a voltage sample up to 1.5 periods old, so it passes the limit while
    # the supply falls. The inverter clips it, as the check on the motor voltage in
    # check_run shows.
    over = s.t[s[m.voltage_use] .> 1 + 1.0e-9]
    @test all(0.5 .<= over .<= 0.5015)
    @test maximum(s[m.voltage_use]) < 1.05
end

@testset "Another motor winding at 200 V" begin
    for turns in (0.9, 0.8)
        rate, m, s = check_run(ElectromechanicalActuatorWindingTransient(; turns))
        @test rate ≈ min(100, rate_limit(200; turns)) atol = 0.3
        # The controller must use the data of the changed winding too
        @test s(0.9, idxs = m.machine.motor.i_q) ≈ I_Q / turns rtol = 0.01
        @test maximum(s[m.machine.motor.i_s]) <= 40
        # Same torque and same copper volume, so about the same loss
        @test 35 < s(0.9, idxs = m.machine.motor.P_cu) < 42
    end
end

@testset "The supply returns during the move" begin
    for field_weakening in (false, true)
        rate, m, s =
            check_run(ElectromechanicalActuatorSupplyReturnsTransient(; field_weakening))
        after = s.t .> 0.8
        @test maximum(s[m.machine.motor.i_s][after]) <= 40
        @test maximum(s[m.rate_mm_s][after]) < 115
        # Without field weakening the ram is behind, and catches up at the 110 mm/s speed
        # limit
        @test s(1.2, idxs = m.rate_mm_s) ≈ (field_weakening ? 100 : 110) atol = 1
    end
end

@testset "Deeper sags" begin
    # 170 V needs more current than the 35 A limit allows. The rate falls only a little.
    r = ElectromechanicalActuatorRecoveredTransient(V_drop = 100.0)
    m = symbolic_container(r)
    @test 97 < r.sol(0.9, idxs = m.rate_mm_s) < 100
    # The lowest supplies that keep the current within the rating
    for (analysis, V_drop) in (
            (ElectromechanicalActuatorSagTransient, 80.0),
            (ElectromechanicalActuatorRecoveredTransient, 110.0),
        )
        r = analysis(; V_drop)
        @test maximum(r.sol[symbolic_container(r).machine.motor.i_s]) <= 40
    end
    # Below that, the back-EMF drives more current, but it doesn't run away
    r = ElectromechanicalActuatorSagTransient(V_drop = 90.0)
    m = symbolic_container(r)
    @test 40 < maximum(r.sol[m.machine.motor.i_s]) < 60
    @test minimum(r.sol(0.5:1.0e-4:1.0, idxs = m.rate_mm_s).u) > 50
end

@testset "Wrong magnet flux in both controllers" begin
    for (flux_error, copper) in ((0.05, 221), (-0.05, 185))
        r = ElectromechanicalActuatorFluxErrorTransient(; flux_error)
        m, s = symbolic_container(r), r.sol
        @test s(0.9, idxs = m.rate_mm_s) >= 98
        @test maximum(s[m.machine.motor.i_s]) <= 40
        @test s(0.9, idxs = m.machine.motor.P_cu) ≈ copper rtol = 0.03
    end
    r = ElectromechanicalActuatorFluxErrorTransient(flux_error = 0.1)
    @test r.sol(0.9, idxs = symbolic_container(r).rate_mm_s) ≈ 88 atol = 1
    r = ElectromechanicalActuatorFluxErrorTransient(flux_error = 0.05, V_drop = 90.0)
    @test r.sol(0.9, idxs = symbolic_container(r).rate_mm_s) ≈ 94 atol = 1
end

end
