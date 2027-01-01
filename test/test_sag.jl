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
    @test lowest_rate(r) < RATE
    v, i_q = s(0.6, idxs = [m.filter.v_link, m.drive.motor.i_q])
    @test s(0.6, idxs = m.rate_mm_s) ≈ rate_limit(v, abs(i_q)) rtol = 0.01
    @test abs(s[m.x_mm][end]) < 0.1
    # The inverter runs out of voltage, and the current passes its limit when the bus falls
    @test maximum(s[m.drive.inverter.use]) > 1
    @test maximum(s[m.drive.motor.i_s]) > 1.3 * 22.29
end

# Twice the filter inductance, and capacitors 20 % below their nominal value
const DOUBLE = (L_filter = 600.0e-6,)
const WORST = (; DOUBLE..., C_filter = 20.0e-6, C_branch = 80.0e-6)

@testset "The recommended design in the sag" begin
    for inputs in ((;), DOUBLE, WORST)
        r = SAG(; inputs...)
        @test late_deviation(r) < LIMIT
        @test longest_outside(r) < SHORT
        @test lowest_rate(r) >= RATE
        # The reference is limited to 22.29 A, and the current may pass it by 10 %
        @test maximum(r.sol[symbolic_container(r).drive.motor.i_s]) < 1.1 * 22.29
    end
end

@testset "Flux 5 % above and below nominal" begin
    for flux_error in (0.05, -0.05)
        r = SAG(; flux_error)
        @test longest_outside(r) < SHORT
        # A known limit: the rate is less than the requirement, by less than 5 %
        @test 0.95RATE < lowest_rate(r) < RATE
    end
end

@testset "A filter on all uses of the link voltage" begin
    # It needs no new parts, but it fails when the bus falls
    r = PUBLISHED(;
        w_voltage = 600.0, V_drop = 70.0, field_weakening = true, flux_assumed = 1.05,
        stop = 0.45,
    )
    @test deviation(r, SAG_START) > 100
    @test maximum(r.sol[symbolic_container(r).drive.motor.i_s]) > 2 * 22.29
end

@testset "Field weakening and the input filter" begin
    # With twice the inductance, a 75 µF branch meets the limit at 270 V. In the sag, the link
    # oscillates if field weakening uses the measured voltage directly.
    small = (; DOUBLE..., C_branch = 75.0e-6)
    unfiltered = SAG(; small..., w_weakening = 1.0e6)
    @test deviation(unfiltered, ACCELERATING) < LIMIT
    @test late_deviation(unfiltered) > LIMIT
    @test longest_outside(unfiltered) > SHORT
    @test late_deviation(SAG(; small..., field_weakening = false, stop = 1.0)) < LIMIT
    filtered = SAG(; small...)
    @test longest_outside(filtered) < SHORT
    # The filter is fast enough to keep the rate when the bus falls. A slower one isn't
    @test lowest_rate(filtered) >= RATE
    @test lowest_rate(SAG(; small..., w_weakening = 500.0)) < RATE
end

@testset "The number of pole pairs is an assumption" begin
    # The link is stable with four and six pairs as well
    for p in (4.0, 6.0)
        r = SAG(; WORST..., p, stop = 0.9)
        @test longest_outside(r) < SHORT
        # The rate needs at least five
        @test (lowest_rate(r) >= RATE) == (p == 6.0)
    end
    # Without the voltage filter, even 150 µF isn't enough for four pairs
    r = SAG(; DOUBLE..., C_branch = 150.0e-6, p = 4.0, w_weakening = 1.0e6, stop = 0.9)
    @test longest_outside(r) > SHORT
end

end
