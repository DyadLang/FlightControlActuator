using FlightControlActuator
using Test
using DyadInterface: symbolic_container
using SciMLBase: successful_retcode

const FCA = FlightControlActuator

# TEST_GROUP selects "Generated", "Stroke", "Code" or "Loops"; the default runs all of them.
const GROUP = get(ENV, "TEST_GROUP", "All")

GROUP in ("All", "Generated") && include("../generated/tests.jl")
GROUP in ("All", "Stroke") && include("stroke_tests.jl")
GROUP in ("All", "Code") && include("generated_code_tests.jl")
GROUP in ("All", "Loops") && include("loop_tests.jl")
