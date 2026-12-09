# T5 control (ROUTE3_T_TESTS_PREREG.md, 91e8a33): x'' = -(1 + beta) x with beta a state in [0, 1e-2], to t = 2pi, by
# TaylorModels.jl validated_integ3 (v0.13.1). The final enclosure, evaluated at 5 beta values, must contain the exact
# cos(sqrt(1 + beta) t); a planted shift of 10 x the enclosure radius must be excluded.
using TaylorModels, TaylorModels.ValidatedInteg
const TM = TaylorModels
stepsize(d) = sup(d) > 0 ? sup(d) : inf(d)   # as the package's own test helper
function osc!(dx, x, p, t)
    dx[1] = x[2]
    dx[2] = -(one(x[1]) + x[3]) * x[1]
    dx[3] = zero(x[1])
    nothing
end
X0 = [interval(1.0), interval(0.0), interval(0.0, 0.01)]
sp = JetSpace(8, ["ξ1", "ξ2", "ξ3"])
tend = 2π
t0 = time()
sol = validated_integ3(osc!, X0, 0.0, tend, 4, 20, 1e-20, sp; maxsteps = 2000, parse_eqs = false)
wall = time() - t0
n = lastindex(sol); τ = stepsize(TM.domain(sol, n))
ρ = TaylorModels.ValidatedInteg.reconstruct_rho(sol)   # QR preconditioning: step k's variables are sigma_k = rho_{k-1}(sigma_{k-1})
B = symmetric_box(3, Float64)
# the end state as a function of the original xi, evaluated rigorously at a point xi by pushing sigma through rho
function endenc(ξ)
    σ = interval.(ξ)
    for k in 2:n-1
        σ = [intersect_interval(monotonicity_bounder(ρ[i, k], σ), B[i]) for i in 1:3]
    end
    return evaluate(TM.__evaluate!(deepcopy(sol[n][1][0]), sol[n][1], τ), σ)
end
ok = true; plant_ok = true
for b in (0.0, 0.0025, 0.005, 0.0075, 0.01)
    enc = endenc([0.0, 0.0, (b - 0.005) / 0.005])
    ex = Float64(cos(sqrt(1 + big(b)) * big(tend)))
    global ok &= (inf(enc) <= ex <= sup(enc))
    global plant_ok &= !(inf(enc) <= ex + 10 * radius(enc) <= sup(enc))
    println("beta ", b, " enclosure ", enc, " exact ", ex, " width ", diam(enc))
end
println("T5CTL steps ", length(sol), " wall ", round(wall, digits = 1), " s ; contains exact: ", ok, " ; plant excluded: ", plant_ok, " -> ", ok && plant_ok ? "PASS" : "FAIL")
