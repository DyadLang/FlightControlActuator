# Runs one group of cases and saves their signals and metrics in runs/. The groups are
# independent, so they can run at the same time:
#
#     julia +dyad-3.6.0 -O0 --project=. scripts/save_runs.jl published
#
# Groups: published, options, voltage_filter, damped, sag, sag_margin, cause, sag_time, sag_bus,
# sag_flux, pole_pairs, bus,
# generated_c, simulation, rig, and branch_accel_1, branch_accel_2, branch_accel2L_1,
# branch_accel2L_2, branch_sag2L_1, branch_sag2L_2, branch_unfiltered2L_1 and
# branch_unfiltered2L_2 for the size of the damping branch. After all of them, `scripts/run_record.py` collects the metrics in
# runs/run_record.json.
using FlightControlActuatorDemo
using DyadInterface: symbolic_container
using SciMLBase: successful_retcode
const X = FlightControlActuatorDemo.Examples
const RUNS = joinpath(@__DIR__, "..", "runs")

const PUBLISHED = X.SpoilerActuatorTransient
const DAMPED = X.SpoilerActuatorDampedFilterTransient
const SLOW = 2pi * 1000
# The recommended design in a sag from 270 V to 200 V. The values are in the Dyad model
const SAG = X.SpoilerActuatorSagTransient
const GENERATED = X.SpoilerActuatorGeneratedCTransient
const PUBLISHED_SAG = (V_drop = 70.0, field_weakening = true, flux_assumed = 1.03)
const DOUBLE_L = (L_filter = 600.0e-6,)
const WORST = (; DOUBLE_L..., C_filter = 20.0e-6, C_branch = 80.0e-6)
const SMALL = (; DOUBLE_L..., C_branch = 75.0e-6)

# Time windows. The motor accelerates in the first. In the second, the ram moves at full rate
# before the sag. Another window covers the 0.1 s after the start of the sag. After
# LATE_START, the sag has settled, the panel is almost closed and the drive draws the most power.
# That window ends when the position loop starts to slow the ram, which `slowing` finds.
const ACCELERATING = (0.05, 0.09)
const STEADY = (0.2, 0.3)
const LATE_START = 0.55
const LIMIT = 6.0
# Time (s) inside the limit that ends a transient. It is longer than a period of any oscillation
# of the filter, so an oscillation counts as one long transient
const SETTLED = 5.0e-3

const GROUPS = Dict(
    "published" => [
        ("published", PUBLISHED, (;), 0.8),
        ("published_250", PUBLISHED, (V_bus = 250.0,), 0.12),
        ("published_2L", PUBLISHED, DOUBLE_L, 0.12),
        ("sag_published", PUBLISHED, PUBLISHED_SAG, 0.8),
    ],
    "options" => [
        ("slow_loop", PUBLISHED, (w_current = SLOW,), 0.12),
        ("series_resistor", PUBLISHED, (R_damping = 0.65,), 0.12),
        ("slow_loop_2L", PUBLISHED, (; w_current = SLOW, DOUBLE_L...), 0.12),
        ("series_resistor_2L", PUBLISHED, (; R_damping = 0.65, DOUBLE_L...), 0.12),
    ],
    # The laboratory drive filters the measured link voltage at 600 rad/s
    "voltage_filter" => [
        ("voltage_filter", PUBLISHED, (w_voltage = 600.0,), 0.12),
        ("voltage_filter_2L", PUBLISHED, (; w_voltage = 600.0, DOUBLE_L...), 0.12),
        ("voltage_filter_sag", PUBLISHED, (; w_voltage = 600.0, PUBLISHED_SAG...), 0.8),
        ("voltage_filter_fast", PUBLISHED, (w_voltage = 2000.0,), 0.12),
        ("voltage_filter_fast_sag", PUBLISHED, (; w_voltage = 2000.0, PUBLISHED_SAG...), 0.8),
    ],
    "damped" => [
        ("damped", DAMPED, (;), 0.8),
        ("damped_2L", DAMPED, DOUBLE_L, 0.8),
        ("damped_250", DAMPED, (V_bus = 250.0,), 0.12),
        ("damped_280", DAMPED, (V_bus = 280.0,), 0.12),
        ("damped_low_C", DAMPED, (C_filter = 20.0e-6, C_branch = 80.0e-6), 0.12),
    ],
    "sag" => [
        ("sag_no_weakening", SAG, (field_weakening = false, flux_assumed = 1.0), 1.0),
        ("sag", SAG, (;), 0.8),
    ],
    "sag_margin" => [
        ("sag_2L", SAG, DOUBLE_L, 0.8),
        # A smaller branch meets the requirement, but leaves the 6 V band in the acceleration
        ("sag_2L_50uF", SAG, (; DOUBLE_L..., C_branch = 50.0e-6), 0.8),
        ("sag_2L_low_C", SAG, WORST, 0.8),
        # Capacitors 20 % low, without the filter on the voltage that field weakening uses
        (
            "sag_2L_low_C_unfiltered", SAG,
            (; WORST..., w_rise = 1.0e6), 0.8,
        ),
    ],
    # A 75 µF branch with twice the inductance is stable at 270 V, without the voltage filter.
    # These runs show what makes it oscillate in the sag. Each changes one thing.
    "cause" => [
        ("cause_270V", SAG, (; SMALL..., w_rise = 1.0e6, V_drop = 0.0), 0.8),
        ("cause_unfiltered", SAG, (; SMALL..., w_rise = 1.0e6), 0.8),
        ("cause_no_weakening", SAG, (; SMALL..., field_weakening = false), 1.0),
        ("cause_filtered", SAG, SMALL, 0.8),
        ("cause_slow_filter", SAG, (; SMALL..., w_rise = 500.0, w_fall = 500.0), 0.8),
    ],
    # The sag can start at any time. The controller samples every 0.5 ms, and these sags start
    # between two samples. Twice the inductance, and capacitors 20 % low
    "sag_time" => [
        ("sag_at_60ms", SAG, (; WORST..., t_sag = 0.0602), 1.0),
        ("sag_at_100ms", SAG, (; WORST..., t_sag = 0.1002), 0.8),
        ("sag_at_600ms", SAG, (; WORST..., t_sag = 0.6002), 0.8),
        ("sag_at_690ms", SAG, (; WORST..., t_sag = 0.6902), 0.8),
        # A filter with one speed: its output is late when the bus falls
        ("one_speed_at_100ms", SAG, (; WORST..., t_sag = 0.1002, w_rise = 3000.0, w_fall = 3000.0), 0.8),
    ],
    # From the highest and the lowest bus voltage in steady state, with twice the inductance. The
    # nominal capacitors are the worst case for the rate
    "sag_bus" => [
        ("sag_280V_at_100ms", SAG, (; DOUBLE_L..., V_bus = 280.0, V_drop = 80.0, t_sag = 0.1002), 0.8),
        ("sag_280V_at_690ms", SAG, (; DOUBLE_L..., V_bus = 280.0, V_drop = 80.0, t_sag = 0.6911), 0.8),
        ("sag_250V_at_100ms", SAG, (; DOUBLE_L..., V_bus = 250.0, V_drop = 50.0, t_sag = 0.1002), 0.8),
        ("sag_250V_at_690ms", SAG, (; DOUBLE_L..., V_bus = 250.0, V_drop = 50.0, t_sag = 0.6911), 0.8),
        # The bus falls in 0.2 ms instead of 1 ms
        ("fast_sag_at_690ms", SAG, (; DOUBLE_L..., t_sag = 0.6902, t_edge = 0.2e-3), 0.8),
    ],
    # Motor flux above and below nominal
    "sag_flux" => [
        ("flux_1_percent_high", SAG, (flux_error = 0.01, t_sag = 0.1002), 0.8),
        ("flux_2_percent_high", SAG, (flux_error = 0.02, t_sag = 0.1002), 0.8),
        ("flux_high_at_100ms", SAG, (; DOUBLE_L..., flux_error = 0.05, t_sag = 0.1002), 0.8),
        ("flux_low_at_100ms", SAG, (; DOUBLE_L..., flux_error = -0.05, t_sag = 0.1002), 0.8),
        ("flux_low_at_690ms", SAG, (; DOUBLE_L..., flux_error = -0.05, t_sag = 0.6902), 0.8),
    ],
    # The source gives no number of pole pairs
    "pole_pairs" => [
        ("sag_3_pole_pairs", SAG, (p = 3.0,), 1.0),
        ("sag_4_pole_pairs", SAG, (p = 4.0,), 1.0),
        ("sag_6_pole_pairs", SAG, (p = 6.0,), 0.8),
        # The worst case for the link: twice the inductance and capacitors 20 % low
        ("worst_3_pole_pairs", SAG, (; WORST..., p = 3.0), 1.0),
        ("worst_4_pole_pairs", SAG, (; WORST..., p = 4.0), 1.0),
        ("worst_6_pole_pairs", SAG, (; WORST..., p = 6.0), 0.8),
        # A larger capacitor instead of the voltage filter, and a filter that is too fast
        (
            "unfiltered_4_pole_pairs", SAG,
            (; DOUBLE_L..., C_branch = 150.0e-6, p = 4.0, w_rise = 1.0e6), 1.0,
        ),
        ("fast_filter_4_pole_pairs", SAG, (; WORST..., p = 4.0, w_rise = 3000.0, w_fall = 3000.0), 1.0),
    ],
    # A bus with 100 µH and 50 mΩ. In series with the filter, it has the same effect on the
    # link as a larger inductance and resistance in the filter.
    "bus" => [
        ("published_bus", PUBLISHED, (L_filter = 400.0e-6, R_damping = 0.17), 0.12),
        ("series_resistor_bus", PUBLISHED, (L_filter = 400.0e-6, R_damping = 0.7), 0.12),
        ("damped_bus", DAMPED, (L_filter = 400.0e-6, R_damping = 0.17), 0.12),
        ("published_resistive_bus", PUBLISHED, (R_damping = 0.32,), 0.12),
    ],
    "generated_c" => [("generated_c", GENERATED, (;), 0.8)]
)
const BRANCHES = Dict("1" => [25, 40, 50, 75], "2" => [100, 125, 150, 200])

json(x::AbstractString) = "\"$x\""
json(x::Union{Bool, Integer}) = string(x)
json(x::Real) = string(round(x, sigdigits = 7))
json(x::Union{NamedTuple, Dict}) =
    "{" * join(("\"$k\": " * json(v) for (k, v) in pairs(x)), ", ") * "}"
metric(value, unit) = Dict("value" => value, "unit" => unit)

function save_metrics(name, component, inputs, metrics)
    text = Dict(
        "id" => name,
        "component" => "FlightControlActuatorDemo.Examples.$component",
        "inputs" => inputs,
        "metrics" => metrics,
    )
    write(joinpath(RUNS, "$name.metrics.json"), json(text) * "\n")
    values = sort(["$k = $(round(v["value"], sigdigits = 6))" for (k, v) in metrics])
    println(name, ": ", join(values, ", "))
    return flush(stdout)
end

function save_csv(name, names, columns)
    return open(joinpath(RUNS, "$name.csv"), "w") do io
        println(io, join(names, ","))
        for i in eachindex(first(columns))
            println(io, join((round(c[i], sigdigits = 6) for c in columns), ","))
        end
    end
end

within(t, (a, b)) = findall(x -> a <= x < b, t)

"Find the time at which the position loop starts to slow the ram: at `v_max / w_pos` = 1.42 mm."
function slowing(s, m)
    k = findfirst(<(1.42), s[m.x_mm])
    return k === nothing ? s.t[end] : s.t[k]
end

"""
    longest_outside(t, off)

Find the longest time (s) from the first to the last instant of a transient in which `off` is above
`LIMIT`. A transient ends when `off` stays within the limit for `SETTLED`.
"""
function longest_outside(t, off)
    longest, first, last = 0.0, NaN, NaN
    for (now, d) in zip(t, off)
        d > LIMIT || continue
        (isnan(first) || now - last > SETTLED) && (first = now)
        last = now
        longest = max(longest, last - first)
    end
    return longest
end
average(t, y) = sum((y[1:(end - 1)] .+ y[2:end]) ./ 2 .* diff(t)) / (t[end] - t[1])

"""
    energy_error(s, m)

Compute the part of the bus energy (%) that the loads, the losses and the stored energy
don't account for. It covers the filter, motor, screw and panel.
"""
function energy_error(s, m)
    t = s.t
    integral(y) = sum((y[1:(end - 1)] .+ y[2:end]) ./ 2 .* diff(t))
    change(y) = y[end] - y[1]
    f, motor, screw, panel = m.filter, m.drive.motor, m.screw, m.spoiler
    p = s.ps
    from_bus = integral(s[m.bus.v] .* s[f.inductor.i])
    lost =
        integral(s[f.P_loss]) +
        integral(s[motor.P_cu]) +
        integral(p[screw.bearing_drag.d] .* s[motor.w] .^ 2) +
        integral(p[screw.seal_drag.d] .* s[screw.ram_mass.v] .^ 2) +
        integral(p[screw.screw_stiffness.d] .* s[screw.screw_stiffness.v_rel] .^ 2) +
        integral(p[panel.attachment.d] .* s[panel.attachment.v_rel] .^ 2) +
        integral(p[panel.hinge_damping.d] .* s[panel.panel.w] .^ 2)
    to_air = -integral(s[panel.air_load.M] .* s[panel.panel.w])
    stored =
        change(p[f.inductor.L] .* s[f.inductor.i] .^ 2) / 2 +
        change(p[f.capacitor.C] .* s[f.capacitor.v] .^ 2) / 2 +
        change(1.5 .* p[motor.Ld] .* s[motor.i_s] .^ 2) / 2 +
        change(p[motor.J] .* s[motor.w] .^ 2) / 2 +
        change(p[screw.ram_mass.m] .* s[screw.ram_mass.v] .^ 2) / 2 +
        change(p[screw.screw_stiffness.c] .* s[screw.screw_stiffness.s_rel] .^ 2) / 2 +
        change(p[panel.attachment.c] .* s[panel.attachment.s_rel] .^ 2) / 2 +
        change(p[panel.panel.J] .* s[panel.panel.w] .^ 2) / 2
    if hasproperty(f, :P_branch)
        lost += integral(s[f.P_branch])
        stored += change(p[f.branch_capacitor.C] .* s[f.branch_capacitor.v] .^ 2) / 2
    end
    return 100 * abs(from_bus - lost - to_air - stored) / from_bus
end

function save_stroke(name, analysis, inputs, stop)
    r = analysis(; stop, inputs...)
    s, m = r.sol, symbolic_container(r)
    successful_retcode(s) || error("$name did not finish")
    t = s.t
    link, bus, current = s[m.filter.v_link], s[m.bus.v], s[m.drive.motor.i_s]
    rate = s[m.rate_mm_s]
    off = abs.(link .- bus)
    k = within(t, ACCELERATING)
    in_sag = analysis in (SAG, GENERATED) || haskey(inputs, :V_drop)
    metrics = Dict(
        "accel_deviation" => metric(maximum(off[k]), "V"),
        "lowest_link" => metric(minimum(link[k]), "V"),
        "highest_link" => metric(maximum(link[k]), "V"),
        "peak_power" => metric(maximum(s[m.P_drive][k]), "W"),
        "peak_current" => metric(maximum(current), "A"),
    )
    # Split the deviation: the average over 1 ms is the voltage drop, and the rest is ripple
    g = (ACCELERATING[1] - 5.0e-4):1.0e-5:(ACCELERATING[2] + 5.0e-4)
    d = s(g, idxs = m.link_deviation).u
    use = s(g, idxs = m.drive.inverter.use).u
    metrics["peak_voltage_use"] = metric(100 * maximum(use), "%")
    # The requirement: how far the link goes from the bus, and for how long
    e = ACCELERATING[1]:1.0e-5:stop
    whole = abs.(s(e, idxs = m.link_deviation).u)
    metrics["longest_outside"] = metric(1000 * longest_outside(e, whole), "ms")
    # Both the even grid and the steps of the solver, so that no peak is missed
    metrics["stroke_deviation"] =
        metric(max(maximum(whole), maximum(off[t .>= ACCELERATING[1]])), "V")
    slow = [sum(d[(j - 50):(j + 50)]) / 101 for j in 51:(length(d) - 50)]
    metrics["drop"] = metric(maximum(abs, slow), "V")
    metrics["ripple"] = metric(maximum(abs, d[51:(end - 50)] .- slow), "V")
    if stop > 0.7
        slow_down = slowing(s, m)
        if startswith(name, "cause_")
            # The windows of the live request
            metrics["request_deviation"] = metric(maximum(off[within(t, (0.55, 0.69))]), "V")
            metrics["request_rate"] = metric(minimum(rate[within(t, (0.09, 0.69))]), "mm/s")
        end
        g = ACCELERATING[2]:1.0e-4:slow_down
        metrics["lowest_rate"] = metric(minimum(s(g, idxs = m.rate_mm_s).u), "mm/s")
        for (label, window) in (("steady", STEADY), ("late", (LATE_START, slow_down)))
            k = within(t, window)
            merge!(
                metrics,
                Dict(
                    "$(label)_rate" => metric(average(t[k], rate[k]), "mm/s"),
                    "$(label)_lowest_rate" => metric(minimum(rate[k]), "mm/s"),
                    "$(label)_deviation" => metric(maximum(off[k]), "V"),
                    "$(label)_lowest_link" => metric(minimum(link[k]), "V"),
                    "$(label)_highest_link" => metric(maximum(link[k]), "V"),
                    "$(label)_current" => metric(average(t[k], current[k]), "A"),
                    "$(label)_power" =>
                        metric(average(t[k], s[m.P_drive][k]), "W"),
                    "$(label)_filter_loss" =>
                        metric(average(t[k], s[m.filter.P_loss][k]), "W"),
                    "$(label)_copper_loss" =>
                        metric(average(t[k], s[m.drive.motor.P_cu][k]), "W"),
                ),
            )
        end
        closed = findfirst(<(1.0), s[m.x_mm])
        merge!(
            metrics,
            Dict(
                "time_to_close" => metric(t[closed] - 0.05, "s"),
                "start_angle" => metric(s[m.spoiler.delta_deg][1], "deg"),
                "final_angle" => metric(s[m.spoiler.delta_deg][end], "deg"),
                "final_ram" => metric(s[m.x_mm][end], "mm"),
                "energy_error" => metric(energy_error(s, m), "%"),
            ),
        )
    end
    # The start of the sag and the stop of the ram are short transients. They have their own numbers
    t_sag = get(inputs, :t_sag, 0.35)
    entry = (t_sag, t_sag + 0.1)
    for (label, (first, last)) in (("entry", entry), ("arrival", (slowing(s, m), stop)))
        (label == "entry" ? in_sag && stop > entry[2] : stop > 0.7) || continue
        g = first:1.0e-5:min(last, stop)
        d = abs.(s(g, idxs = m.link_deviation).u)
        merge!(
            metrics,
            Dict(
                "$(label)_deviation" => metric(maximum(d), "V"),
                "$(label)_time_outside" => metric(0.01 * count(>(LIMIT), d), "ms"),
                "$(label)_lowest_link" =>
                    metric(minimum(s(g, idxs = m.filter.v_link).u), "V"),
                "$(label)_highest_link" =>
                    metric(maximum(s(g, idxs = m.filter.v_link).u), "V"),
            ),
        )
    end
    signals = [
        "link_V" => m.filter.v_link, "bus_V" => m.bus.v, "power_W" => m.P_drive,
        "rate_mm_s" => m.rate_mm_s, "ram_mm" => m.x_mm,
        "spoiler_deg" => m.spoiler.delta_deg, "i_d_A" => m.drive.motor.i_d,
        "i_q_A" => m.drive.motor.i_q,
    ]
    # 20 µs in the window that matters, which resolves the 1.8 kHz oscillation. The time counts
    # from the command, or from the sag. With fewer than five pole pairs, the link oscillates earlier.
    start, zero = in_sag ? (get(inputs, :p, 5.0) < 5 ? 0.6 : 0.65, 0.35) : (0.045, 0.05)
    grid = start:2.0e-5:(start + 0.05)
    values(g, x) = [s(g, idxs = last(y)).u for y in x]
    window = values(grid, signals[1:4])
    save_csv(
        name,
        ["time_ms"; first.(signals[1:4]); "deviation_V"],
        [1000 .* (grid .- zero), window..., abs.(window[1] .- window[2])],
    )
    if name in ("sag", "sag_2L")
        g = (t_sag - 2.0e-3):2.0e-5:(t_sag + 1.5e-2)
        save_csv(
            "$(name)_entry",
            ["time_ms"; first.(signals[1:2])],
            [1000 .* (g .- t_sag), values(g, signals[1:2])...],
        )
    end
    if stop > 0.7
        g = 0:1.0e-3:stop
        save_csv(
            "$(name)_stroke",
            ["time_s"; first.(signals)],
            [collect(g), values(g, signals)...],
        )
    end
    if name == "generated_c"
        blocks = SAG(; stop, inputs...)
        b = symbolic_container(blocks)
        g = 0:5.0e-4:stop
        d =
            s(g, idxs = m.spoiler.delta_deg).u .-
            blocks.sol(g, idxs = b.spoiler.delta_deg).u
        metrics["largest_difference_from_blocks"] = metric(maximum(abs, d), "deg")
    end
    component = Dict(
        PUBLISHED => "SpoilerActuator",
        DAMPED => "SpoilerActuatorDampedFilter",
        SAG => "SpoilerActuatorSag",
        GENERATED => "SpoilerActuatorGeneratedC",
    )[analysis]
    return save_metrics(name, component, inputs, metrics)
end

"""
    save_branch(kind, C_uF)

Save the largest difference (V) between link and bus for one branch capacitor and several
branch resistors.
"""
function save_branch(kind, C_uF)
    accelerating = startswith(kind, "accel")
    inputs = endswith(kind, "2L") ? DOUBLE_L : (;)
    if startswith(kind, "unfiltered")
        inputs = (; inputs..., w_rise = 1.0e6)
    end
    metrics = Dict{String, Any}()
    for R_branch in (1.0, 1.5, 2.0, 3.0)
        r = SAG(; stop = accelerating ? ACCELERATING[2] : 0.75, C_branch = C_uF * 1.0e-6, R_branch, inputs...)
        s, m = r.sol, symbolic_container(r)
        k = within(s.t, accelerating ? ACCELERATING : (LATE_START, slowing(s, m)))
        off = maximum(abs.(s[m.filter.v_link][k] .- s[m.bus.v][k]))
        metrics["deviation_$(R_branch)_ohm"] = metric(off, "V")
    end
    return save_metrics(
        "branch_$(kind)_$C_uF",
        "SpoilerActuatorSag",
        (; C_branch = C_uF * 1.0e-6, R_branch = "1.0, 1.5, 2.0 and 3.0", inputs...),
        metrics,
    )
end

"Save the first 40 ms of the published simulation, with its own controller and motor model."
function save_simulation()
    for (name, R_damping) in (("simulation", 0.12), ("simulation_fix", 0.65))
        r = X.PublishedActuatorTransient(; R_damping)
        s, m = r.sol, symbolic_container(r)
        # The published time axis starts at the command
        t = s.t .- 0.005
        link, w = s[m.filter.v_link], s[m.motor.rotor.w]
        k = within(t, (0.01, 0.021))
        middle = sum(link[k]) / length(k)
        up = [t[j] for j in k if link[j] <= middle < link[j + 1]]
        metrics = Dict(
            "lowest_link" => metric(minimum(link[k]), "V"),
            "highest_link" => metric(maximum(link[k]), "V"),
            "time_to_1700" => metric(1000 * t[findfirst(>(1700), w)], "ms"),
            "largest_speed" => metric(maximum(w), "rad/s"),
        )
        if R_damping < 0.5
            f = (length(up) - 1) / (up[end] - up[1])
            metrics["frequency"] = metric(f, "Hz")
        end
        g = 0.005:2.0e-5:0.04
        save_csv(
            name,
            ["time_ms", "link_V", "speed_rad_s"],
            [1000 .* (g .- 0.005), s(g, idxs = m.filter.v_link).u, s(g, idxs = m.motor.rotor.w).u],
        )
        save_metrics(name, "PublishedActuator", (; R_damping), metrics)
    end
    return
end

"Save the laboratory test, with 500 µF as measured and with 1000 µF, which the analysis calls stable."
function save_rig()
    for (name, C_filter) in (("rig", 500.0e-6), ("rig_1000uF", 1000.0e-6))
        r = X.DriveTestRigTransient(; C_filter)
        s, m = r.sol, symbolic_container(r)
        g = 1.4:1.0e-3:2.299
        link = s(g, idxs = m.filter.v_link).u
        supply = s(g, idxs = m.filter.inductor.i).u
        after = findall(>(1.5), g)
        tail = findall(>(2.29 - 5 / 35), g)
        level = sum(link[tail]) / length(tail)
        y, t = link[after] .- level, g[after] .- 1.5
        turning = [
            j for j in 2:(length(y) - 1) if (y[j] - y[j - 1]) * (y[j + 1] - y[j]) < 0
        ]
        size = abs.(diff(y[turning])) ./ 2
        middle = (t[turning[1:(end - 1)]] .+ t[turning[2:end]]) ./ 2
        x, z = middle .- sum(middle) / length(middle), log.(max.(size, 1.0e-6))
        growth = sum(x .* z) / sum(x .^ 2)
        frequency = (length(turning) - 1) / 2 / (t[turning[end]] - t[turning[1]])
        before = findall(<(1.5), g)
        # Average over ten whole periods, because the current oscillates too
        whole = after[turning[end - 20]:(turning[end] - 1)]
        metrics = Dict(
            "frequency" => metric(frequency, "Hz"),
            "growth" => metric(growth, "1/s"),
            "first_swing" => metric(size[1], "V"),
            "last_swing" => metric(size[end], "V"),
            "supply_current_before" => metric(sum(supply[before]) / length(before), "A"),
            "supply_current_after" => metric(sum(supply[whole]) / length(whole), "A"),
        )
        save_csv(
            name, ["time_s", "link_change_V", "supply_A"],
            [collect(g) .- 1.5, link .- level, supply],
        )
        save_metrics(name, "DriveTestRig", (; C_filter), metrics)
    end
    return
end

mkpath(RUNS)
let group = ARGS[1]
    if group == "simulation"
        save_simulation()
    elseif group == "rig"
        save_rig()
    elseif startswith(group, "branch")
        _, kind, part = split(group, "_")
        foreach(C -> save_branch(kind, C), BRANCHES[part])
    else
        foreach(case -> save_stroke(case...), GROUPS[group])
    end
end
