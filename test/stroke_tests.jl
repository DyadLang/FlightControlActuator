# Acceptance numbers, set before any run. The steady rate is read 0.7 s into the move.

"Steady ram rate without field weakening, from the steady-state d/q equations."
function rate_limit(V_dc)
    p, Rs, L, psi = 4, 0.2, 0.5e-3, 0.052
    v_max = 0.95V_dc / sqrt(3)
    i_q = (20e3 * 0.005 / 2pi + 1.8) / 5 / (1.5p * psi)
    volts(w) = hypot(p * w * L * i_q, Rs * i_q + p * w * psi)
    lo, hi = 0.0, 2000.0
    for _ in 1:60
        mid = (lo + hi) / 2
        volts(mid) < v_max ? (lo = mid) : (hi = mid)
    end
    return 1000 * lo / 5 * 0.005 / 2pi
end

function check_run(r)
    m, s = symbolic_container(r), r.sol
    @test successful_retcode(s)
    @test maximum(s[m.machine.motor.v_s] ./ s[m.machine.inverter.v_max]) <= 1 + 1e-9
    supply, load, loss, stored = s(s.t[end], idxs = [m.E_supply, m.E_load, m.E_loss, m.E_stored])
    @test supply ≈ load + loss + stored rtol = 5e-3
    @test s[m.x_mm][end] ≈ 105 atol = 0.05
    return s(0.9, idxs = m.rate_mm_s), m, s
end

@testset "Hand-calculated rate limit" begin
    @test rate_limit(250) ≈ 102.6 atol = 0.1
    @test rate_limit(200) ≈ 81.7 atol = 0.1
end

@testset "Normal supply" begin
    for r in (FCA.RatedTransient(), FCA.LowSupplyTransient())
        rate, m, s = check_run(r)
        @test rate >= 99.5
        @test maximum(s[m.machine.motor.i_s]) <= 40
        @test maximum(s[m.voltage_use]) <= 1 + 1e-9
    end
end

@testset "Sag to 200 V" begin
    rate, m, s = check_run(FCA.SagTransient())
    @test rate ≈ 82 atol = 3
    @test rate ≈ rate_limit(200) atol = 0.2
    # With no field weakening, the back-EMF exceeds the voltage that is left. The motor brakes at
    # just over its 40 A rating for about 1 ms, and stays below the rating after that.
    i_s = s[m.machine.motor.i_s]
    @test maximum(i_s) < 41
    @test all(0.5 .< s.t[i_s .> 40] .< 0.504)
    copper = s(0.9, idxs = m.machine.motor.P_cu)

    rate, m, s = check_run(FCA.RecoveredTransient())
    @test rate >= 98
    @test maximum(s[m.machine.motor.i_s]) <= 40
    @test s(0.9, idxs = m.machine.motor.i_d) ≈ -21.5 atol = 1
    @test 3.5 < s(0.9, idxs = m.machine.motor.P_cu) / copper < 5
    # The command uses a voltage sample up to 1.5 periods old, so it passes the limit while the
    # supply falls. The inverter clips it, as the check on the motor voltage in check_run shows.
    over = s.t[s[m.voltage_use] .> 1 + 1e-9]
    @test all(0.5 .<= over .<= 0.5015)
    @test maximum(s[m.voltage_use]) < 1.05
end
