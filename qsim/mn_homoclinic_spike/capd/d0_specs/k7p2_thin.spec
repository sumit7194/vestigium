# control K7p-thin (amendment A2a: as K7b but the THIN jet planted at C 1 2 3 (beta direction, jet row 3 = K1 row 1, order 1) = 1; K1's reading line must differ); was: control K1 (ROUTE3_D0_PREREG): planar Kepler, mu = 1 + beta, start (1, 0) velocity (0, 1.2), first crossing of x = 0
field kepler
Tstop 1/10
torder 15
tol 1e-14
w 1/100
bbar 1/200
rball 23/100000000000
qcentre 3
ca 1 0 0 0
cb 6/5 0 0 0
nsub 64
qthin 3
nset 2 3 4
load thin3 dev_out/d0v3a/k7p_thin3_beta.jet set2 dev_out/d0v3/k7a_set2.jet set3 dev_out/d0v3/k7a_set3.jet set4 dev_out/d0v3/k7a_set4.jet
