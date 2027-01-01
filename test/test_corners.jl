module CornerTests

include("helpers.jl")

# Twice the filter inductance, and capacitors 20 % below their nominal value
const DOUBLE = (L_filter = 600.0e-6,)
const WORST = (; DOUBLE..., C_filter = 20.0e-6, C_branch = 80.0e-6)

@testset "Sags at other times and from other bus voltages" begin
    for (V_bus, t_sag) in ((270.0, 0.1), (270.0, 0.6), (270.0, 0.67), (280.0, 0.1), (280.0, 0.67))
        r = SAG(; WORST..., V_bus, V_drop = V_bus - 200, t_sag)
        @test link_ok(r)
        @test lowest_rate(r) >= RATE
    end
    # A filter with one speed reacts too late
    @test lowest_rate(SAG(; WORST..., t_sag = 0.1, w_rise = 1250.0, w_fall = 1250.0)) < RATE
end

@testset "Flux 5 % above and below nominal" begin
    for flux_error in (0.05, -0.05)
        r = SAG(; DOUBLE..., flux_error, t_sag = 0.1)
        @test link_ok(r)
        # A known limit: with more flux, the ram is too slow for a short time
        @test (lowest_rate(r) >= RATE) == (flux_error < 0)
    end
end

end
