"""Self-test of d3_float.reading (written before the D3 run). Usage: python -I d3_float_test.py"""
import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import d3_float as D
cases = [(10, 10, "GENUINE"), (19.9, 10, "GENUINE"), (5, 10, "GENUINE"), (100, 10, "WRAPPING"), (99, 10, "IN BETWEEN"),
         (25, 10, "IN BETWEEN"), (4.9, 10, "IN BETWEEN (BELOW)")]
ok = all(D.reading(G, S) == want for G, S, want in cases)
for G, S, want in cases: print(G, S, D.reading(G, S), "ok" if D.reading(G, S) == want else "WRONG")
print("D3 READER SELFTEST " + ("PASS" if ok else "FAIL")); sys.exit(0 if ok else 1)
