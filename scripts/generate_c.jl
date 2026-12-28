# Regenerates c/ from the Dyad component OuterController. Run after `dyad compile .` when
# the controller changes, and commit the result:
#
#     julia +dyad-3.6.0 --project=. scripts/generate_c.jl [folder]
using FlightControlActuatorDemo
const F = FlightControlActuatorDemo.Components
println("Wrote ", F.generate_controller_code(isempty(ARGS) ? F.CONTROLLER_CODE : ARGS[1]))
