using FlightControlActuatorDemo.Examples
using Test
using DyadInterface: symbolic_container
using SciMLBase: successful_retcode

const PUBLISHED = SpoilerActuatorTransient
const DAMPED = SpoilerActuatorDampedFilterTransient
const SAG = SpoilerActuatorSagTransient
# The largest ripple amplitude that MIL-STD-704F allows on a 270 V bus, applied to the link
const LIMIT = 6.0
# The lowest rate allowed: 95 % of the published limit of 57.66 mm/s, rounded up
const RATE = 55.0
const ACCELERATING = (0.05, 0.09)
const SAG_START = (0.35, 0.45)
const LATE_START = 0.55
# No transient of the link may last longer (ms). MIL-STD-704F allows 200 V on the bus for this time
const SHORT = 10.0

"""
    deviation(r, window)

Find the largest difference (V) between the link and the bus in a time window.
"""
deviation(r, window) = maximum(abs, deviations(r, window))
deviations(r, (start, stop)) =
    r.sol(start:1.0e-5:stop, idxs = symbolic_container(r).link_deviation).u

"Find the time (s) at which the position loop starts to slow the ram: at `v_max / w_pos` = 1.42 mm."
function slowing(r)
    k = findfirst(<(1.42), r.sol[symbolic_container(r).x_mm])
    return k === nothing ? r.sol.t[end] : r.sol.t[k]
end

"Find the largest difference (V) late in the stroke, before the ram slows down."
late_deviation(r) = deviation(r, (LATE_START, slowing(r)))

"""
    longest_outside(r)

Find the longest time (ms) from the first to the last instant of a transient in which the link is
more than `LIMIT` from the bus. A transient ends after 5 ms within the limit, which is longer than a
period of any oscillation of the filter.
"""
function longest_outside(r)
    k = findall(d -> abs(d) > LIMIT, deviations(r, (0.05, r.sol.t[end])))
    longest, first = 0, 0
    for i in eachindex(k)
        (i == 1 || k[i] - k[i - 1] > 500) && (first = k[i])
        longest = max(longest, k[i] - first)
    end
    return 0.01 * longest
end

"Find the lowest closing rate (mm/s), from the acceleration until the ram slows down."
lowest_rate(r) =
    minimum(r.sol(0.09:1.0e-4:slowing(r), idxs = symbolic_container(r).rate_mm_s).u)
