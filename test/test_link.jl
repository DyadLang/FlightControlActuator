module LinkTests

include("helpers.jl")

@testset "Five designs while the motor accelerates" begin
    accelerate(analysis; inputs...) =
        deviation(analysis(; stop = 0.1, inputs...), ACCELERATING)
    slow = 2pi * 1000
    # The published filter oscillates, by far more than the limit
    @test accelerate(PUBLISHED) > 90
    # Three changes without a second capacitor reduce the deviation, but not enough
    @test LIMIT < accelerate(PUBLISHED; w_current = slow) < 20
    @test LIMIT < accelerate(PUBLISHED; R_damping = 0.65) < 25
    @test LIMIT < accelerate(PUBLISHED; w_voltage = 600.0) < 20
    # The damping branch meets the limit over the range of steady bus voltages
    for V_bus in (250.0, 270.0, 280.0)
        @test accelerate(DAMPED; V_bus) < LIMIT
    end
    # Twice the inductance halves the power at which the filter becomes unstable
    @test accelerate(PUBLISHED; w_current = slow, L_filter = 600.0e-6) > 90
    @test accelerate(DAMPED; L_filter = 600.0e-6) < LIMIT
    # Capacitors 20 % below their nominal value
    @test accelerate(DAMPED; C_filter = 20.0e-6, C_branch = 120.0e-6) < LIMIT
    # A bus with 100 µH and 50 mΩ in series with the filter
    @test accelerate(DAMPED; L_filter = 400.0e-6, R_damping = 0.17) < LIMIT
    # A branch that is too small
    @test accelerate(DAMPED; C_branch = 25.0e-6) > LIMIT
end

@testset "Closing stroke at 270 V" begin
    r = DAMPED()
    s, m = r.sol, symbolic_container(r)
    @test successful_retcode(s)
    @test lowest_rate(r, LATE) >= RATE
    @test abs(s[m.x_mm][end]) < 0.1
    # The published deflection of the attachment under the air load is 0.4 degrees
    @test s[m.spoiler.delta_deg][end] ≈ 0.4 atol = 0.1
    # The motor never needs more voltage than the inverter has at 270 V
    @test 0.9 < maximum(s[m.drive.inverter.use]) < 1
    # The link also stays within the limit when the ram stops
    @test deviation(r, ARRIVAL) < LIMIT
    # Steady link voltage by hand: the bus less the drop across the two series resistances
    link, current = s(0.6, idxs = m.filter.v_link), s(0.6, idxs = m.filter.inductor.i)
    @test link ≈ 270 - (0.12 + 0.1) * current atol = 0.2
end

@testset "The ram stops with twice the filter inductance" begin
    # This is a known exception. The current falls so fast that the inductance alone changes the
    # voltage by more than the limit, for a short time.
    r = DAMPED(L_filter = 600.0e-6)
    @test LIMIT < deviation(r, ARRIVAL) < 9
    @test time_outside(r, ARRIVAL) < 1
end

end
