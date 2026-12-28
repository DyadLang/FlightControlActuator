# `GROUP` selects "Generated", "Stroke", "Code" or "Loops". `All` runs every group.
const GROUP = get(ENV, "GROUP", "All")

if GROUP in ("All", "Generated")
    include("test_generated.jl")
end
if GROUP in ("All", "Stroke")
    include("test_stroke.jl")
end
if GROUP in ("All", "Code")
    include("test_generated_code.jl")
end
if GROUP in ("All", "Loops")
    include("test_loops.jl")
end
