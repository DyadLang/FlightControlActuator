module SagTests

include("helpers.jl")

const POLES, RS, LS = 5, 0.25, 0.225e-3
const PSI = 0.129 / (sqrt(3) * POLES)
const RATIO = 30872          # motor radians per metre of ram travel

"""
    rate_limit(V_link, i_q)

Compute the closing rate (mm/s) at which the motor needs all of the link voltage, without
field weakening. It solves the same steady d/q equations as the model, but separately.
"""
function rate_limit(V_link, i_q)
    lo, hi = 0.0, 5000.0
    for _ in 1:60
        w = (lo + hi) / 2
        v = hypot(POLES * w * LS * i_q, RS * i_q + POLES * w * PSI)
        v < 0.95 * V_link / sqrt(3) ? (lo = w) : (hi = w)
    end
    return 1000 * lo / RATIO
end

@testset "Sag to 200 V without field weakening" begin
    r = SAG(field_weakening = false, flux_assumed = 1.0, stop = 1.0)
    s, m = r.sol, symbolic_container(r)
    @test 40 < lowest_rate(r, LATE) < 50
    v, i_q = s(0.6, idxs = [m.filter.v_link, m.drive.motor.i_q])
    @test s(0.6, idxs = m.rate_mm_s) ≈ rate_limit(v, abs(i_q)) rtol = 0.01
    @test abs(s[m.x_mm][end]) < 0.1
    # The inverter runs out of voltage, and the current passes its limit when the bus falls
    @test maximum(s[m.drive.inverter.use]) > 1
    @test maximum(s[m.drive.motor.i_s]) > 1.3 * 22.29
end

@testset "Sag to 200 V with field weakening" begin
    for flux_error in (0.0, 0.05, -0.05)
        r = SAG(; flux_error)
        m = symbolic_container(r)
        @test lowest_rate(r, LATE) >= RATE
        @test deviation(r, LATE) < LIMIT
        # The reference is limited to 22.29 A. The current passes it briefly by a few percent
        @test maximum(r.sol[m.drive.motor.i_s]) < 1.05 * 22.29
    end
end

@testset "The start of the sag and the stop of the ram" begin
    # The bus falls by 70 V in 1 ms, and the capacitors follow it late. This is a short transient
    # that the 6 V limit for steady state doesn't cover.
    r = SAG()
    @test LIMIT < deviation(r, SAG_START) < 12
    @test time_outside(r, SAG_START) < 3
    @test deviation(r, ARRIVAL) < LIMIT
    r = SAG(L_filter = 600.0e-6)
    @test LIMIT < deviation(r, SAG_START) < 20
    @test LIMIT < deviation(r, ARRIVAL) < 13
    @test time_outside(r, SAG_START) + time_outside(r, ARRIVAL) < 5
    # Filtering the measured voltage needs no new parts, but it fails when the bus falls
    r = PUBLISHED(;
        w_voltage = 600.0, V_drop = 70.0, field_weakening = true, flux_assumed = 1.05,
        stop = 0.45,
    )
    @test deviation(r, SAG_START) > 100
    @test maximum(r.sol[symbolic_container(r).drive.motor.i_s]) > 2 * 22.29
end

@testset "The size of the damping branch in the sag" begin
    inputs = (L_filter = 600.0e-6, stop = 0.7)
    @test deviation(SAG(; inputs...), LATE) < LIMIT
    @test deviation(SAG(; inputs..., C_filter = 20.0e-6, C_branch = 120.0e-6), LATE) < LIMIT
    @test deviation(SAG(; inputs..., C_branch = 50.0e-6), LATE) > 2LIMIT
    # Field weakening causes this oscillation. It sets the current from the link voltage
    without = (field_weakening = false, flux_assumed = 1.0)
    @test deviation(SAG(; inputs..., without..., C_branch = 50.0e-6), LATE) < LIMIT
end

@testset "The rate depends on the assumed number of pole pairs" begin
    for p in (4.0, 5.0)
        r = SAG(; p, stop = 0.7)
        # The flux follows from the published back-EMF constant
        flux = r.sol.ps[symbolic_container(r).drive.motor.psi_m]
        @test flux ≈ 0.129 / (sqrt(3) * p)
        @test (lowest_rate(r, LATE) >= RATE) == (p == 5.0)
    end
end

end
