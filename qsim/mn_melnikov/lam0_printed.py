"""lam0_printed.py: lambda_0 = exp(2 pi kappa / Upsilon_theta), the check kappa^2 = (1-E^2)(r_t-r_u)(r_u-r_4), F_t and the
first-order slope t'(0) from the coefficients with m <= 2 (not the certified bound), at both levels, from the certified
G1 / G1p balls of CHECKS.json and printed/CHECKS_printed.json. Arb, 256 bits. Paper version 4, Appendix A item 4.
Usage (from this folder): python -I lam0_printed.py > lam0_printed.out"""
from pathlib import Path
HERE = Path(__file__).resolve().parent
import json
from flint import arb,ctx
ctx.prec=256
pi=arb.pi()
for tag,fn,key in(('exact',str(HERE / 'CHECKS.json'),'G1'),('printed',str(HERE / 'printed' / 'CHECKS_printed.json'),'G1p')):
    d=json.load(open(fn))[key]
    k,u=arb(d['kappa']),arb(d['Upsilon']); lam=(2*pi*k/u).exp(); print(tag,'lambda0',lam.str(22),'>26.8605',bool(lam>arb('26.8605')))
    E=arb(d['E']);rt,r4=arb(d['rt']),arb(d['r4']);ru=arb(d['ru']) if 'ru' in d else arb(16)
    print('  kappa^2-(1-E^2)(rt-ru)(ru-r4) =',(k*k-(1-E*E)*(rt-ru)*(ru-r4)).str(5))
    M,a=arb(5),arb(3);L=arb(d['L'])
    D=rt*rt-2*M*rt+a*a; P=E*(rt*rt+a*a)-a*L
    Ft=(1-E*E)*(rt-ru)**2*(rt-r4)/(2*D); print('  F_t',Ft.str(12))
    Q=arb(d['Q'])
    L2=arb(json.load(open(fn))['L2_beta']['value']); L4=arb(json.load(open(fn))['L4_beta']['value'])
        # L''(3pi/2) = -2*sum (2m)^2 L_2m cos(2m 3pi/2) ; m=1: cos3pi=-1 ; m=2: cos 6pi=1
    Lpp = -2*(4*L2*(-1) + 16*L4*1)
    print('  Lpp(m<=2)',Lpp.str(10),' t0',(u**2*Lpp/(2*16*Ft**2)).str(12))
