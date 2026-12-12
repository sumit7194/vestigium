# G1 (ROUTE3_T_TESTS_PREREG.md, amendment G, f9d396b): TaylorModels.jl v0.13.1 validated_integ3 on the pendulum + J1 toy
# (TheBridge learning/wrapping_plots.py's system, as an ODE): q' = v, v' = -(1+p) sin q, V1' = V2, V2' = -(1+p) cos q V1,
# p' = 0; q0 = 1, v0 = 0, V1 = 1, V2 = 0, p in [-0.01, 0.01]; to T = 50. Truth: RK4 h 1e-3 at 41 p values.
# Reading: SURVIVES SHEAR if it reaches T with the q and V1 enclosure widths within 10x the truth's at every step end.
# Usage: julia --project=<env> g1_pendulum.jl ORDERQ
using TaylorModels, TaylorModels.ValidatedInteg
const TM = TaylorModels
stepsize(d) = sup(d) > 0 ? sup(d) : inf(d)
orderQ = parse(Int, ARGS[1]); orderT = 20; Tend = 50.0
function pend!(dx, x, p, t)
    dx[1] = x[2]
    dx[2] = -(one(x[1]) + x[5]) * sin(x[1])
    dx[3] = x[4]
    dx[4] = -(one(x[1]) + x[5]) * cos(x[1]) * x[3]
    dx[5] = zero(x[1])
    nothing
end
# truth
function rk4truth(p, ts)
    y = [1.0, 0.0, 1.0, 0.0]; t = 0.0; h = 1e-3; out = Vector{Vector{Float64}}()
    f(y) = [y[2], -(1 + p) * sin(y[1]), y[4], -(1 + p) * cos(y[1]) * y[3]]
    for tt in ts
        while t < tt - 1e-12
            hh = min(h, tt - t); k1 = f(y); k2 = f(y .+ hh / 2 .* k1); k3 = f(y .+ hh / 2 .* k2); k4 = f(y .+ hh .* k3)
            y = y .+ hh / 6 .* (k1 .+ 2k2 .+ 2k3 .+ k4); t += hh
        end
        push!(out, copy(y))
    end
    return out
end
X0 = [interval(1.0), interval(0.0), interval(1.0), interval(0.0), interval(-0.01, 0.01)]
sp = JetSpace(2 * orderQ, ["q", "v", "V1", "V2", "p"])
t0 = time(); sol = nothing; err = ""
try
    global sol = validated_integ3(pend!, X0, 0.0, Tend, orderQ, orderT, parse(Float64, get(ENV, "G1_ABSTOL", "1e-20")), sp; maxsteps = 20000, parse_eqs = false)
catch e
    global err = sprint(showerror, e)
end
wall = time() - t0
if sol === nothing
    println("G1FAIL orderQ $orderQ wall $(round(wall, digits=1)) s ; ", first(err, 400)); exit(0)
end
n = lastindex(sol); B = symmetric_box(5, Float64)
ts = Float64[]; qw = Float64[]; vw = Float64[]
for k in 2:n
    τ = stepsize(TM.domain(sol, k)); push!(ts, Float64(TM.expansion_point(sol, k) + τ))
    push!(qw, Float64(diam(monotonicity_bounder(TM.__evaluate!(deepcopy(sol[k][1][0]), sol[k][1], τ), B))))
    push!(vw, Float64(diam(monotonicity_bounder(TM.__evaluate!(deepcopy(sol[k][3][0]), sol[k][3], τ), B))))
end
ps = range(-0.01, 0.01, length = 41); tr = [rk4truth(p, ts) for p in ps]
worst = 0.0; worstV = 0.0; tw = 0.0
for i in eachindex(ts)
    qt = maximum(tr[j][i][1] for j in 1:41) - minimum(tr[j][i][1] for j in 1:41)
    Vt = maximum(tr[j][i][3] for j in 1:41) - minimum(tr[j][i][3] for j in 1:41)
    rq, rV = qw[i] / qt, vw[i] / Vt
    if max(rq, rV) > max(worst, worstV); global tw = ts[i]; end
    global worst = max(worst, rq); global worstV = max(worstV, rV)
    (i % max(1, length(ts) ÷ 10) == 0 || i == length(ts)) && println("G1STEP t $(round(ts[i], digits=3)) q enc $(qw[i]) true $qt ratio $(round(rq, sigdigits=4)) ; V1 enc $(vw[i]) true $Vt ratio $(round(rV, sigdigits=4))")
end
reached = ts[end] >= Tend - 1e-9
println("G1END orderQ $orderQ steps $(length(sol)) t_reached $(ts[end]) wall $(round(wall, digits=1)) s ; worst ratio q $(round(worst, sigdigits=4)) V1 $(round(worstV, sigdigits=4)) (worst at t $(round(tw, digits=2))) -> ", reached && worst <= 10 && worstV <= 10 ? "SURVIVES SHEAR" : "FAILS")
