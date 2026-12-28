module LoopTests

import FlightControlActuatorDemo as FCA
using FlightControlActuatorDemo.Examples
using Test
using DyadInterface: symbolic_container

include(joinpath(pkgdir(FCA), "scripts", "margins.jl"))

@testset "Loop margins over the normal supply range" begin
    for V in (250.0, 270.0, 280.0)
        pm, gm, _ = classical_margins(
            ElectromechanicalActuatorCruisePositionMargins(V_nominal = V).S,
        )
        @test pm >= 45
        @test gm >= 6
        pm, gm, _ =
            classical_margins(ElectromechanicalActuatorCruiseSpeedMargins(V_nominal = V).S)
        @test pm >= 45
        @test gm >= 6
    end
end

@testset "Sampled controller and continuous twin agree on a surface step" begin
    r, twin = ElectromechanicalActuatorSurfaceStepTransient(),
        ElectromechanicalActuatorTwinSurfaceStepTransient()
    a, b = symbolic_container(r), symbolic_container(twin)
    t = 0:1.0e-3:0.7
    d = r.sol(t, idxs = a.surface.delta_deg).u .- twin.sol(t, idxs = b.surface.delta_deg).u
    @test maximum(abs.(d)) < 0.25
    @test abs(d[end]) < 0.01
end

end
