# Runs one case and saves its signals and metrics in runs/. Cases are independent, so they
# can run at the same time:
#
#     julia +dyad-3.6.0 -O0 --project=. scripts/save_runs.jl rated
#
# Cases: rated, low_supply, sag, recovered, supply_returns, flux_error, flux_error_180V,
# winding_1_0, winding_0_9, winding_0_8, generated_c, step, step_twin, sweep, margins. After
# all of them, `scripts/run_record.py` collects the metrics in runs/run_record.json.
using FlightControlActuatorDemo
using DyadInterface: symbolic_container
using SciMLBase: successful_retcode
const F = FlightControlActuatorDemo.Examples
const RUNS = joinpath(@__DIR__, "..", "runs")

const CASES = Dict(
    "rated" => (
        F.ElectromechanicalActuatorRatedTransient,
        "ElectromechanicalActuator",
        (V_nominal = 270.0,),
    ),
    "low_supply" => (
        F.ElectromechanicalActuatorLowSupplyTransient,
        "ElectromechanicalActuator",
        (V_nominal = 250.0,),
    ),
    "sag" => (
        F.ElectromechanicalActuatorSagTransient,
        "ElectromechanicalActuator",
        (V_drop = 70.0, field_weakening = false),
    ),
    "recovered" => (
        F.ElectromechanicalActuatorRecoveredTransient,
        "ElectromechanicalActuator",
        (V_drop = 70.0, field_weakening = true),
    ),
    "supply_returns" => (
        F.ElectromechanicalActuatorSupplyReturnsTransient,
        "ElectromechanicalActuator",
        (V_drop = 70.0, t_recover = 0.8, field_weakening = true),
    ),
    "flux_error" => (
        F.ElectromechanicalActuatorFluxErrorTransient,
        "ElectromechanicalActuator",
        (V_drop = 70.0, field_weakening = true, flux_error = 0.05),
    ),
    "flux_error_180V" => (
        () -> F.ElectromechanicalActuatorFluxErrorTransient(V_drop = 90.0),
        "ElectromechanicalActuator",
        (V_drop = 90.0, field_weakening = true, flux_error = 0.05),
    ),
    "winding_1_0" => (
        () -> F.ElectromechanicalActuatorWindingTransient(turns = 1.0),
        "ElectromechanicalActuator",
        (V_drop = 70.0, turns = 1.0),
    ),
    "winding_0_9" => (
        () -> F.ElectromechanicalActuatorWindingTransient(turns = 0.9),
        "ElectromechanicalActuator",
        (V_drop = 70.0, turns = 0.9),
    ),
    "winding_0_8" => (
        () -> F.ElectromechanicalActuatorWindingTransient(turns = 0.8),
        "ElectromechanicalActuator",
        (V_drop = 70.0, turns = 0.8),
    ),
    "generated_c" => (
        F.ElectromechanicalActuatorGeneratedCTransient,
        "ElectromechanicalActuatorGeneratedC",
        (V_drop = 70.0, field_weakening = true),
    ),
    "step" => (
        F.ElectromechanicalActuatorSurfaceStepTransient,
        "ElectromechanicalActuator",
        (step_deg = 5.0,),
    ),
    "step_twin" => (
        F.ElectromechanicalActuatorTwinSurfaceStepTransient,
        "ElectromechanicalActuatorTwin",
        (step_deg = 5.0,),
    )
)

json(x::AbstractString) = "\"$x\""
json(x::Union{Bool, Integer}) = string(x)
json(x::Real) = string(round(x, sigdigits = 7))
json(x::Union{NamedTuple, Dict}) =
    "{" * join(("\"$k\": " * json(v) for (k, v) in pairs(x)), ", ") * "}"
metric(value, unit) = Dict("value" => value, "unit" => unit)

save_metrics(name, model, inputs, metrics) = write(
    joinpath(RUNS, "$name.metrics.json"),
    json(
        Dict(
            "id" => name,
            "component" => "FlightControlActuatorDemo.Examples.$model",
            "inputs" => inputs,
            "metrics" => metrics,
        ),
    ) * "\n"
)

function save_run(name)
    analysis, model, inputs = CASES[name]
    r = analysis()
    s, m = r.sol, symbolic_container(r)
    successful_retcode(s) || error("$name did not finish")
    motor = m.machine.motor
    signals = [
        "time_s" => nothing, "supply_V" => m.supply.v, "ram_mm" => m.x_mm,
        "rate_mm_s" => m.rate_mm_s,
        "lag_mm" => m.lag_mm, "surface_deg" => m.surface.delta_deg,
        "i_d_A" => motor.i_d, "i_q_A" => motor.i_q,
        "voltage_use" => m.voltage_use, "copper_loss_W" => motor.P_cu,
    ]
    t = 0:(name == "generated_c" ? 5.0e-4 : 1.0e-3):s.t[end]
    columns = [isnothing(x) ? collect(t) : s(t, idxs = x).u for (_, x) in signals]
    open(joinpath(RUNS, "$name.csv"), "w") do io
        println(io, join(first.(signals), ","))
        for i in eachindex(t)
            println(io, join((round(c[i], sigdigits = 7) for c in columns), ","))
        end
    end
    metrics = Dict(
        "peak_current" => metric(maximum(s[motor.i_s]), "A"),
        "max_voltage_command" => metric(maximum(s[m.voltage_use]), "of the limit"),
        "max_motor_voltage" => metric(
            maximum(s[motor.v_s] ./ s[m.machine.inverter.v_max]),
            "of the limit",
        ),
        "final_surface" => metric(s[m.surface.delta_deg][end], "deg")
    )
    if s.t[end] > 1
        supply, load, loss, stored =
            s(s.t[end], idxs = [m.E_supply, m.E_load, m.E_loss, m.E_stored])
        merge!(
            metrics,
            Dict(
                "steady_rate" => metric(s(0.9, idxs = m.rate_mm_s), "mm/s"),
                "steady_i_d" => metric(s(0.9, idxs = motor.i_d), "A"),
                "steady_i_q" => metric(s(0.9, idxs = motor.i_q), "A"),
                "steady_voltage_use" =>
                    metric(s(0.9, idxs = m.voltage_use), "of the limit"),
                "steady_copper_loss" => metric(s(0.9, idxs = motor.P_cu), "W"),
                "lowest_rate_after_sag" =>
                    metric(minimum(s(0.5:1.0e-4:1.0, idxs = m.rate_mm_s).u), "mm/s"),
                "largest_rate" => metric(maximum(s[m.rate_mm_s]), "mm/s"),
                "lowest_supply_current" => metric(minimum(s[m.machine.inverter.i_dc]), "A"),
                "supply_current" => metric(s(0.9, idxs = m.machine.inverter.i_dc), "A"),
                "largest_lag" => metric(maximum(s[m.lag_mm]), "mm"),
                "energy_from_supply" => metric(supply, "J"),
                "energy_error" =>
                    metric(100abs(supply - load - loss - stored) / supply, "%")
            ),
        )
    end
    if name == "generated_c"
        blocks = F.ElectromechanicalActuatorRecoveredTransient()
        b = symbolic_container(blocks)
        d =
            s(t, idxs = m.surface.delta_deg).u .-
            blocks.sol(t, idxs = b.surface.delta_deg).u
        metrics["largest_difference_from_blocks"] = metric(maximum(abs, d), "deg")
    end
    save_metrics(name, model, inputs, metrics)
    return println(
        name,
        ": ",
        join(
            sort(["$k = $(round(v["value"], sigdigits = 6))" for (k, v) in metrics]),
            ", ",
        ),
    )
end

"""
    save_sweep()

Save the steady rate, cost and peak current for deeper sags, with and without field
weakening.
"""
function save_sweep()
    metrics = Dict{String, Any}()
    open(joinpath(RUNS, "sweep.csv"), "w") do io
        println(
            io,
            "field_weakening,supply_V,rate_mm_s,i_d_A,i_q_A,copper_loss_W,voltage_use," *
                "peak_current_A",
        )
        for field_weakening in (false, true),
                V_drop in (40.0, 70.0, 80.0, 90.0, 100.0, 110.0, 120.0)

            r = F.ElectromechanicalActuatorSagTransient(; V_drop, field_weakening)
            s, m = r.sol, symbolic_container(r)
            motor = m.machine.motor
            row = [
                270 - V_drop;
                s(
                    0.9,
                    idxs = [m.rate_mm_s, motor.i_d, motor.i_q, motor.P_cu, m.voltage_use],
                );
                maximum(s[motor.i_s])
            ]
            println(
                io,
                field_weakening,
                ",",
                join((round(x, sigdigits = 6) for x in row), ","),
            )
            case = "$(Int(270 - V_drop))V" * (field_weakening ? "_weakened" : "")
            for (name, value, unit) in (
                    ("rate", row[2], "mm/s"),
                    ("i_d", row[3], "A"),
                    ("copper_loss", row[5], "W"),
                    ("peak_current", row[7], "A"),
                )
                metrics["$(name)_$case"] = metric(value, unit)
            end
        end
    end
    save_metrics(
        "sweep",
        "ElectromechanicalActuator",
        (V_drop = "40 to 120", field_weakening = "false and true"),
        metrics,
    )
    return print(read(joinpath(RUNS, "sweep.csv"), String))
end

function save_margins()
    include(joinpath(@__DIR__, "margins.jl"))
    metrics = Dict{String, Any}()
    open(joinpath(RUNS, "margins.csv"), "w") do io
        println(io, "loop,supply_V,phase_margin_deg,gain_margin_dB,peak_sensitivity")
        for (loop, analysis) in (
                    ("position", F.ElectromechanicalActuatorCruisePositionMargins),
                    ("speed", F.ElectromechanicalActuatorCruiseSpeedMargins),
                ),
                V in (250.0, 270.0, 280.0)

            pm, gm, Ms = Base.invokelatest(classical_margins, analysis(V_nominal = V).S)
            println(
                io,
                join(
                    (
                        loop,
                        V,
                        round(pm, digits = 2),
                        round(gm, digits = 2),
                        round(Ms, digits = 3),
                    ),
                    ",",
                ),
            )
            metrics["$(loop)_phase_margin_$(Int(V))V"] = metric(pm, "deg")
            metrics["$(loop)_gain_margin_$(Int(V))V"] = metric(gm, "dB")
        end
    end
    save_metrics(
        "margins",
        "ElectromechanicalActuatorCruise",
        (V_nominal = "250, 270 and 280",),
        metrics,
    )
    return print(read(joinpath(RUNS, "margins.csv"), String))
end

mkpath(RUNS)
ARGS[1] == "margins" ? save_margins() :
    ARGS[1] == "sweep" ? save_sweep() : save_run(ARGS[1])
