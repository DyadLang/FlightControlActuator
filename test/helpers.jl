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
const LATE = (0.55, 0.69)
const ARRIVAL = (0.69, 0.8)

"""
    deviation(r, window)

Find the largest difference (V) between the link and the bus in a time window.
"""
deviation(r, window) = maximum(abs, deviations(r, window))
deviations(r, (start, stop)) =
    r.sol(start:1.0e-5:stop, idxs = symbolic_container(r).link_deviation).u

"""
    time_outside(r, window)

Add up the time (ms) in a window in which the link is more than `LIMIT` from the bus.
"""
time_outside(r, window) = 0.01 * count(d -> abs(d) > LIMIT, deviations(r, window))

"Find the lowest closing rate (mm/s) in a time window."
lowest_rate(r, (start, stop)) =
    minimum(r.sol(start:1.0e-4:stop, idxs = symbolic_container(r).rate_mm_s).u)
