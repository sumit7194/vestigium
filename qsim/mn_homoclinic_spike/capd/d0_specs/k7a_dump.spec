# control K7a (amendment A2: K1 with every pass dumped); was: control K1 (ROUTE3_D0_PREREG): planar Kepler, mu = 1 + beta, start (1, 0) velocity (0, 1.2), first crossing of x = 0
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
dump dev_out/d0v3/k7a
