"""g0_budget.py: G0, the float error budget (ROUTE3_T_TESTS_PREREG.md, amendment G). Saved 2026-12-12 from the inline script that
made capd/dev_out/rt/g0_budget.out on 2026-12-09; unchanged. Usage, from capd/dev_out/rt: python3 ../../../g0_budget.py"""
import re
rows=[l for l in open('t3_ballnorm.out') if l.startswith('BALL ')]
rel=[float(re.search(r'eps1/\|J1\| ([0-9.e+-]+)',l).group(1)) for l in rows]
s2=rel[1:]   # S2's 8 legs (the first row is D0's node 8 at beta 0.005)
eps_t_11=sum(s2)
print("G0 eps_t (S2's 8 legs, r 1e-11) = %.3e"%eps_t_11)
for r in (1e-11,1e-5):
    e=eps_t_11*r/1e-11
    for b0 in (1e-3,2e-3,0.03):
        t=1.003e-3*b0
        print("  r %.0e beta0 %.3g : eps_t %.3e |t(beta0)| %.3e ratio %.3g -> %s"%(r,b0,e,t,e/t,"CLOSABLE" if e<=t/10 else "NOT CLOSABLE"))
print("beta0 rule (2 eps_t / 1.003e-3, up to 1e-3): %.3e -> 1e-3"%(2*eps_t_11/1.003e-3))
