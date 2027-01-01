module CornerTests

include("helpers.jl")

# Twice the filter inductance, and capacitors 20 % below their nominal value
const DOUBLE = (L_filter = 600.0e-6,)
const WORST = (; DOUBLE..., C_filter = 20.0e-6, C_branch = 80.0e-6)

# The controller samples every 0.5 ms. Most of these sags start between two samples
@testset "Sags at other times and from other bus voltages" begin
    for (V_bus, t_sag) in ((270.0, 0.1002), (270.0, 0.6902), (280.0, 0.1002), (280.0, 0.6911))
        for filter in (DOUBLE, WORST)
            r = SAG(; filter..., V_bus, V_drop = V_bus - 200, t_sag)
            @test link_ok(r)
            @test lowest_rate(r) >= RATE
        end
    end
    # A filter with one speed of 3000 rad/s is still too late, but too fast for four pole pairs
    one = (; WORST..., w_rise = 3000.0, w_fall = 3000.0)
    @test lowest_rate(SAG(; one..., t_sag = 0.1002)) < RATE
    @test !link_ok(SAG(; one..., p = 4.0, stop = 0.9))
end

@testset "Flux above and below nominal" begin
    # A known limit: with 2 % more flux, the ram is too slow for a short time
    for flux_error in (-0.05, 0.01, 0.02)
        r = SAG(; flux_error, t_sag = 0.1002)
        @test link_ok(r)
        @test (lowest_rate(r) >= RATE) == (flux_error < 0.015)
    end
end

end
