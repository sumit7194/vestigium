# T5 check: mn_field.jl against the C++ field at 3 points (field_probe_cpp.out); Float64 and BigFloat; must agree to 1e-13 relative.
include("mn_field.jl")
worst = 0.0
for l in eachline(joinpath(@__DIR__, "field_probe_cpp.out"))
    t = split(l); z = parse.(Float64, t[2:6]); F = parse.(Float64, t[8:11])
    for T in (Float64, BigFloat)
        setprecision(BigFloat, 128)
        zz = T.(z); c = (T(4), T(-1)/3, zz[5], T(big"0.93528150456799871854"), T(big"12.972532035607280691")); o = zeros(T, 4)
        mn_field(zz, o, c)
        global worst = max(worst, maximum(abs.(Float64.(o) .- F) ./ max.(1.0, abs.(F))))
    end
end
println("FIELDCHECK max rel diff ", worst, worst <= 1e-13 ? " PASS" : " FAIL")
