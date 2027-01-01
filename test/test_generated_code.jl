module GeneratedCodeTests

import FlightControlActuatorDemo as FCA
using FlightControlActuatorDemo.Examples
using Test
using DyadInterface: symbolic_container

@testset "Generated C closes the spoiler like the Dyad blocks" begin
    # The filter without a damping branch would magnify small differences, so this uses the
    # recommended design in the sag, where every part of the controller is active.
    blocks = SpoilerActuatorSagTransient()
    code = SpoilerActuatorGeneratedCTransient()
    a, b = symbolic_container(blocks), symbolic_container(code)
    t = 0:5.0e-4:0.8     # the controller's sample times
    angle_a = blocks.sol(t, idxs = a.spoiler.delta_deg).u
    angle_b = code.sol(t, idxs = b.spoiler.delta_deg).u
    @test maximum(abs.(angle_a .- angle_b)) <= 0.01
    @test maximum(angle_a) - minimum(angle_a) > 17
end

"""
    drive(dir; field_weakening, i_max)

Run a compiled controller over a fixed input sequence and return both outputs per tick.
"""
function drive(dir; field_weakening, i_max)
    code = FCA.Components.ControllerSession()
    settings = (;
        field_weakening, w_pos = 40.6, w_speed = 2pi * 100, v_max = 0.05766, i_max,
        k_screw = 30872, J_total = 2.774e-5, p = 5, Rs = 0.25, Ls = 0.225e-3,
        psi_m = 0.0149, m_max = 0.95, w_rise = 1000, w_fall = 1e6,
    )
    FCA.Components.begin_controller!(
        code,
        [Float64(settings[s]) for s in FCA.Components.CONTROLLER_SETTINGS],
        FCA.Components.compile_controller_code(dir),
    )
    return map(0:3999) do n
        t = n * FCA.Components.CONTROLLER_PERIOD
        # A stroke with tracking error, speed ripple and a sag, so that every branch runs
        x_ref = 0.055 * min(t, 1.05)
        x = x_ref - 2.0e-3 * sin(3t)
        w = 1700 * (t < 1.05) * (1 + 0.05sin(40t))
        FCA.Components.step_controller!(
            code,
            x_ref,
            x,
            w,
            0.5 < t < 1.5 ? 200.0 : 270.0,
            1.0,
        )
        (code.i_d_ref[], code.i_q_ref[])
    end
end

@testset "The C runs only at the period it was generated for" begin
    @test_throws "generated for a period" FCA.Components.DigitalOuterController(
        name = :c,
        generated_c = true,
        Ts = 1.0e-3,
    )
end

@testset "The committed C matches the Dyad source" begin
    # The order of the terms in a sum changes from one generation to the next, so the .c
    # files are compared by what they compute. If this fails, run scripts/generate_c.jl.
    dir = mktempdir()
    script = joinpath(pkgdir(FCA), "scripts", "generate_c.jl")
    julia = `$(Base.julia_cmd()) --startup-file=no --project=$(Base.active_project())`
    run(`$julia $script $dir`)
    @test sort(readdir(dir)) == sort(readdir(FCA.Components.CONTROLLER_CODE))
    for file in ("actuator_controller.h", "actuator_controller_config.c")
        @test read(joinpath(dir, file), String) ==
            read(joinpath(FCA.Components.CONTROLLER_CODE, file), String)
    end
    for weakening in (false, true)
        fresh = drive(dir; field_weakening = weakening, i_max = 22.29)
        committed =
            drive(FCA.Components.CONTROLLER_CODE; field_weakening = weakening, i_max = 22.29)
        @test maximum(maximum(abs.(a .- b)) for (a, b) in zip(fresh, committed)) < 1.0e-9
        @test any(<(-10), first.(committed)) == weakening
        @test maximum(last.(committed)) > 10
    end
end

end
