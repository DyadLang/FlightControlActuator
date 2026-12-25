@testset "Generated C flies the sag like the Dyad blocks" begin
    blocks, code = FCA.RecoveredTransient(), FCA.RecoveredGeneratedCTransient()
    a, b = symbolic_container(blocks), symbolic_container(code)
    t = 0:5e-4:1.8     # the controller's sample times
    angle_a = blocks.sol(t, idxs = a.surface.delta_deg).u
    angle_b = code.sol(t, idxs = b.surface.delta_deg).u
    @test maximum(abs.(angle_a .- angle_b)) <= 0.01
    @test maximum(angle_a) - minimum(angle_a) > 50
end

"Run a compiled controller over a fixed input sequence and return both outputs at each tick."
function drive(dir; field_weakening, i_max)
    code = FCA.ControllerSession()
    settings = (; field_weakening, w_pos = 2pi * 5, w_speed = 2pi * 40, v_max = 0.11, i_max, k_screw = 2pi * 5 / 0.005,
        J_total = 2.1e-4, p = 4, Rs = 0.2, Ls = 0.5e-3, psi_m = 0.052, m_max = 0.95)
    FCA.begin_controller!(code, [Float64(settings[s]) for s in FCA.CONTROLLER_SETTINGS], FCA.compile_controller_code(dir))
    return map(0:3999) do n
        t = n * FCA.CONTROLLER_PERIOD
        # A stroke with tracking error, speed ripple and a sag, so that every branch runs
        x_ref, v_ref = 0.1 * min(t, 1.05), t < 1.05 ? 0.1 : 0.0
        x = x_ref - 2e-3 * sin(3t)
        w = 628 * (t < 1.05) * (1 + 0.05sin(40t))
        FCA.step_controller!(code, x_ref, v_ref, x, w, 0.5 < t < 1.5 ? 200.0 : 270.0, 1.0)
        (code.i_d_ref[], code.i_q_ref[])
    end
end

@testset "The C runs only at the period it was generated for" begin
    @test_throws "generated for a period" FCA.DigitalOuterController(name = :c, generated_c = true, Ts = 1e-3)
end

@testset "The committed C matches the Dyad source" begin
    # The order of the terms in a sum changes from one generation to the next, so the .c files
    # are compared by what they compute. If this fails, run scripts/generate_c.jl.
    dir = mktempdir()
    script = joinpath(pkgdir(FCA), "scripts", "generate_c.jl")
    run(`$(Base.julia_cmd()) --startup-file=no --project=$(Base.active_project()) $script $dir`)
    @test sort(readdir(dir)) == sort(readdir(FCA.CONTROLLER_CODE))
    for file in ("actuator_controller.h", "actuator_controller_config.c")
        @test read(joinpath(dir, file), String) == read(joinpath(FCA.CONTROLLER_CODE, file), String)
    end
    for weakening in (false, true)
        fresh = drive(dir; field_weakening = weakening, i_max = 35.0)
        committed = drive(FCA.CONTROLLER_CODE; field_weakening = weakening, i_max = 35.0)
        @test maximum(maximum(abs.(a .- b)) for (a, b) in zip(fresh, committed)) < 1e-9
        @test any(<(-10), first.(committed)) == weakening
        @test maximum(last.(committed)) > 10
    end
end
