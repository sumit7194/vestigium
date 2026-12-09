# T5 (ROUTE3_T_TESTS_PREREG.md, 91e8a33): TaylorModels.jl v0.13.1 validated_integ3 on D0's node-8 leg, beta in [0, 1e-2].
# validated_integ3 reduces a Taylor-model initial condition to a box (cache.jl init_cache_VI3), so the start's beta-dependence
# (tm_wall's curve: x = ca0 + ca1 d, px = cb0 + cb1 d, py on the shell, d = beta - bbar) is carried by a change of
# variables: x = q1 + ca1 d, px = q3 + cb1 d, py = q4 + P(d), with P the shell's py Taylor polynomial in d (degree 8,
# TaylorModels' rigorous remainder added to q4's radius). beta' = 0, so q' = the field's own derivative. The start is then
# the box q ~ ball (radius rb), d in [-5e-3, 5e-3].
# Usage: julia --project=<env> t5_mn.jl TEND ORDERQ PREC(64|128) [ORDERT] [ABSTOL]
using TaylorModels, TaylorModels.ValidatedInteg
const TM = TaylorModels
include(joinpath(@__DIR__, "mn_field.jl"))
stepsize(d) = sup(d) > 0 ? sup(d) : inf(d)
TEND = parse(Float64, ARGS[1]); orderQ = parse(Int, ARGS[2]); prec = parse(Int, ARGS[3])
orderT = length(ARGS) > 3 ? parse(Int, ARGS[4]) : 20
T = prec == 64 ? Float64 : BigFloat
prec == 64 || setprecision(BigFloat, prec)
abstol = length(ARGS) > 4 ? parse(Float64, ARGS[5]) : (prec == 64 ? 1e-12 : 1e-20)
const CA0, CA1 = T(big"3.1548990329323012"), T(big"1.2040006024531968")
const CB0, CB1 = T(big"0.358795768709061"), T(big"-0.1979050398278323")
const BBAR, HW = T(1) / 200, T(1) / 200
const PE, PL = T(big"0.93528150456799871854"), T(big"12.972532035607280691")
const RB = 1e-11
# the shell's py as a Taylor model in d over [-HW, HW] (rigorous remainder), degree 8
dTM = TaylorModel1(8, interval(T(0)), interval(-HW, HW))
function lift_py(x, px, b)
    c = (4 + 0 * x, (-1 + 0 * x) / 3, b, PE + 0 * x, PL + 0 * x); g = [zero(x), zero(x), zero(x)]
    mn_lift([x, zero(x)], g, c)
    return sqrt((-1 - g[1] * px * px - 2 * g[3]) / g[2])
end
pyTM = lift_py(CA0 + CA1 * dTM, CB0 + CB1 * dTM, BBAR + dTM)
const PCO = [T(mid(constant_term(polynomial(pyTM)[k]))) for k in 0:8]   # point coefficients
pyrad = mag(remainder(pyTM)) + RB
function P(d)   # plain Horner (TaylorModel1 has no muladd)
    r = PCO[end] + zero(d)
    for k in length(PCO)-1:-1:1
        r = r * d + PCO[k]
    end
    return r
end
function mn5!(dq, q, p, t)
    d = q[5]
    z = [q[1] + CA1 * d, q[2], q[3] + CB1 * d, q[4] + P(d), BBAR + d]
    c = (4 + zero(q[1]), (-1 + zero(q[1])) / 3, z[5], PE + zero(q[1]), PL + zero(q[1]))
    out = [zero(q[1]) for _ in 1:4]
    mn_field(z, out, c)
    dq[1] = out[1]; dq[2] = out[2]; dq[3] = out[3]; dq[4] = out[4]; dq[5] = zero(q[1])
    nothing
end
X0 = [interval(CA0 - RB, CA0 + RB), interval(T(0)), interval(CB0 - RB, CB0 + RB), interval(PCO[1] - pyrad, PCO[1] + pyrad), interval(-HW, HW)]
sp = JetSpace(2 * orderQ, ["q1", "q2", "q3", "q4", "d"])
println("T5RUN TEND $TEND orderQ $orderQ orderT $orderT prec $prec abstol $abstol ; py remainder ", mag(remainder(pyTM)))
flush(stdout)
t0 = time()
sol = nothing; err = ""
try
    global sol = validated_integ3(mn5!, X0, T(0), T(TEND), orderQ, orderT, T(abstol), sp; maxsteps = 20000, parse_eqs = false)
catch e
    global err = sprint(showerror, e, catch_backtrace())
end
wall = time() - t0
if sol === nothing
    println("T5FAIL wall $(round(wall, digits=1)) s ; ", first(err, 3000))
else
    n = lastindex(sol); B = symmetric_box(5, Float64)
    tend_reached = Float64(TM.expansion_point(sol, n) + stepsize(TM.domain(sol, n)))
    for k in 2:n
        τ = stepsize(TM.domain(sol, k))
        tk = Float64(TM.expansion_point(sol, k) + τ)
        q1 = TM.__evaluate!(deepcopy(sol[k][1][0]), sol[k][1], τ); dd = TM.__evaluate!(deepcopy(sol[k][5][0]), sol[k][5], τ)
        xr = monotonicity_bounder(q1 + CA1 * dd, B)       # x = q1 + CA1 d as one Taylor model, then bounded (no wrapping)
        xw = Float64(diam(xr))
        println("T5STEP k $k t $(round(tk, digits=4)) xwidth $(xw)")
    end
    println("T5END steps $(length(sol)) t_reached $(tend_reached) wall $(round(wall, digits=1)) s")
end
