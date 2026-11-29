// Route-1 pilot, development harness 1 (NOT proof code; no claims). Claude Opus 5.5 (Quantum), 2026-11-28.
// The MN field with beta carried as a 5th STATE variable (beta' = 0), so that d/dbeta comes out of CAPD's C^2 jet.
// mode "jet": integrate the C^2 time map over [0, T] from a thin point (x, y, px, py, beta) and print the value,
// the Jacobian column d/dbeta, and selected Hessian entries, for comparison with float finite differences.
// mode "ret" (D2): the C^2 section return map in reduced coordinates u = (x, px, beta) on y = 0, H = -1/2:
//   lift L(u) = (x, 0, px, p_y(x, px, beta), beta) as its own C^2 map, the flow to Tstop then the CAPD C^2 Poincare map,
//   and the chain rule; prints P, DP (2x3) and TRUE second derivatives d2P (2x3x3) for a float finite-difference check.
// mode "fpw" (D3): the fixed point uniformly over beta in [b0, b1] by a parametric Krawczyk argument for
//   G(z, beta) = P(L(z, beta)) - z, z = (x, px), on the ball zbar + [-r, r]^2, and the drift c'(beta) = -(D_z G)^-1 d_beta G.
//   C^1 passes; the lifted initial set is the mean-value enclosure L(mid U) + DL(U)(U - mid U), and D(P o L) = DP . DL(U).
// mode "fpw ... form" (D3b): form = plain (D3, C^1 box), mv (mean-value: thin D at the centre + D2(box) . offset, from a C^2
//   pass over the box) or both (the INTERSECTION of the C^2 pass's plain D(box) and the mean-value form; A3's rule).
// mode "lem" (D4): the lemma hypotheses (K1)-(K4) over Z = (w_beta + T[-delta, delta]^2) x B and the bounds H_beta, H_uu, H_ubeta
//   (ROUTE1_LEMMA_DRAFT), with every set derivative by A3's intersection rule; also re-certifies w_beta and encloses c'.
// mode "bvp spec" (D5): stage 0 the parametric fixed point in frame coordinates; stage 1 thin centre passes; stage 2 C^2 node
//   sets over the ball x B; the componentwise parametric Krawczyk for the half BVP; X' (so s'); v, v' and [t'].
// Usage: r1_dev jet T x y px py beta  |  r1_dev ret Tstop x px beta order tol  |  r1_dev fpw Tstop xbar pxbar b0 b1 r order tol
#include "capd/capdlib.h"
#include "capd/mpcapdlib.h"
#include <gmp.h>
#include <cstdio>
#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "proof_guard.h"
using capd::MpInterval; using capd::autodiff::Node; typedef capd::MpFloat R; typedef capd::MpIVector IV; typedef capd::MpIMatrix IM;
struct RepAccess : capd::multiPrec::MpReal { static constexpr auto rep = &RepAccess::mpfr_rep; };
static MpInterval Qs(const std::string& s) {   // exact rational "p/q" or integer, outward-rounded
  mpq_t q; mpq_init(q); if (mpq_set_str(q, s.c_str(), 10) != 0) throw std::runtime_error("bad rational " + s); mpq_canonicalize(q);
  R lo, hi; mpfr_set_q(lo.*RepAccess::rep, q, MPFR_RNDD); mpfr_set_q(hi.*RepAccess::rep, q, MPFR_RNDU); mpq_clear(q); return MpInterval(lo, hi);
}
static std::string e(const MpInterval& x) { R m = x.mid().leftBound(); char* s = nullptr; mpfr_asprintf(&s, "%.30Re", m.*RepAccess::rep); std::string o(s); mpfr_free_str(s);
  R w = x.rightBound() - x.leftBound(); char* t = nullptr; mpfr_asprintf(&t, "%.2Re", w.*RepAccess::rep); o += " w " + std::string(t); mpfr_free_str(t); return o; }
inline Node mn_exp(const Node& a) { return capd_proof::node_exp(a); }
inline MpInterval mn_exp(const MpInterval& a) { return exp(a); }
#include "gen/mn_field.h"
// state (x, y, px, py, beta); params (k, alpha, E, L, zero)
void mn_vf5(Node, Node in[], int, Node o[], int, Node par[], int) {
  Node c[5] = {par[0], par[1], in[4], par[2], par[3]}; mn_field<Node>(in, o, c); o[4] = par[4];
}
// the lift: vars (x, px, beta) -> state (x, 0, px, p_y, beta); params (k, alpha, E, L, zero)
void lift5(Node, Node in[], int, Node o[], int, Node par[], int) {
  Node c[5] = {par[0], par[1], in[2], par[2], par[3]}; Node xy[2] = {in[0], par[4]}, g[3]; mn_lift<Node>(xy, g, c);
  o[0] = in[0]; o[1] = par[4]; o[2] = in[1]; o[3] = sqrt((-1 - g[0] * in[1] * in[1] - 2 * g[2]) / g[1]); o[4] = in[2];
}
static void setpar(capd::MpIMap& f) {
  f.setParameter(0, Qs("4")); f.setParameter(1, Qs("-1/3")); f.setParameter(2, Qs("93528150456799871854/100000000000000000000"));
  f.setParameter(3, Qs("12972532035607280691/1000000000000000000")); f.setParameter(4, MpInterval(0));
}
// Taylor coefficient -> true second derivative (CAPD stores h(i,j,c) with the 1/2 on the diagonal only; see ROUTE1_DEV_LOG D1)
static MpInterval d2(const capd::MpIHessian& H, int i, int j, int c) { return j == c ? 2 * H(i, j, c) : (j < c ? H(i, j, c) : H(i, c, j)); }
static int run_ret(int argc, char** argv) {
  if (argc < 8) { std::cerr << "usage: r1_dev ret Tstop x px beta order tol\n"; return 2; }
  int order = std::stoi(argv[6]); double tol = std::stod(argv[7]);
  capd::MpIMap f(mn_vf5, 5, 5, 5); setpar(f);
  capd::MpIMap L(lift5, 3, 5, 5, 2); setpar(L);
  IV u(3); u[0] = Qs(argv[3]); u[1] = Qs(argv[4]); u[2] = Qs(argv[5]);
  IM DL(5, 3); capd::MpIHessian HL(5, 3); IV x0 = L(u, DL, HL);
  capd_proof::require_finite_all(x0, "lift");
  capd::MpIC2OdeSolver solver(f, order); solver.setAbsoluteTolerance(tol); solver.setRelativeTolerance(tol);
  capd::MpIC2TimeMap tm(solver); capd::MpC2Rect2Set s(x0);
  MpInterval T = Qs(argv[2]); tm(T, s);
  IV cS = (IV)s; if (!(cS[1].rightBound() < 0)) throw std::runtime_error("y(Tstop) < 0 not certified");
  capd::MpICoordinateSection section(5, 1); capd::MpIC2PoincareMap pm(solver, section, capd::poincare::MinusPlus);
  IM Dphi(5, 5); capd::MpIHessian Hphi(5, 5); MpInterval rt; IV P = pm(s, Dphi, Hphi, rt);
  IM DP(5, 5); capd::MpIHessian D2P(5, 5); pm.computeDP(P, Dphi, Hphi, DP, D2P);
  capd_proof::require_finite_all(P, "P"); capd_proof::require_finite_all(DP, "DP");
  int out[2] = {0, 2};
  for (int a = 0; a < 2; ++a) std::printf("P %d %s\n", a, e(P[out[a]]).c_str());
  for (int a = 0; a < 2; ++a) for (int b = 0; b < 3; ++b) {     // D(P o L) = DP DL
    MpInterval acc(0); for (int j = 0; j < 5; ++j) acc += DP[out[a]][j] * DL[j][b]; std::printf("D %d %d %s\n", a, b, e(acc).c_str()); }
  for (int a = 0; a < 2; ++a) for (int b = 0; b < 3; ++b) for (int c = b; c < 3; ++c) {   // d2(P o L) = d2P(DL, DL) + DP d2L
    MpInterval acc(0); int i = out[a];
    for (int j = 0; j < 5; ++j) for (int k = 0; k < 5; ++k) acc += d2(D2P, i, j, k) * DL[j][b] * DL[k][c];
    for (int j = 0; j < 5; ++j) acc += DP[i][j] * d2(HL, j, b, c);
    std::printf("D2 %d %d %d %s\n", a, b, c, e(acc).c_str()); }
  return 0;
}
// one C^1 return of the lifted box U (3-D: x, px, beta) -> value box P (x, px) and D (2 x 3) = rows(x, px) of DP . DL(U)
struct Ret { IV P; IM D; };
static Ret ret1(capd::MpIMap& f, capd::MpIMap& L, const IV& U, const MpInterval& Tstop, int order, double tol) {
  IV um(3); for (int i = 0; i < 3; ++i) um[i] = MpInterval(U[i].mid().leftBound());
  IM DLm(5, 3); IV xm = L(um, DLm); IM DLU(5, 3); L(U, DLU);
  IV X0 = xm + DLU * (U - um);                     // mean-value enclosure of L(U)
  capd_proof::require_finite_all(X0, "lift box");
  IV c(5); for (int i = 0; i < 5; ++i) c[i] = MpInterval(X0[i].mid().leftBound());
  capd::MpIOdeSolver solver(f, order); solver.setAbsoluteTolerance(tol); solver.setRelativeTolerance(tol);
  capd::MpITimeMap tm(solver); capd::MpC1Rect2Set s(c, IV(X0 - c)); MpInterval T = Tstop; tm(T, s);
  IV cS = (IV)s; if (!(cS[1].rightBound() < 0)) throw std::runtime_error("y(Tstop) < 0 not certified");
  capd::MpICoordinateSection section(5, 1); capd::MpIPoincareMap pm(solver, section, capd::poincare::MinusPlus);
  IM Dphi(5, 5); MpInterval rt; IV P = pm(s, Dphi, rt); IM DP = pm.computeDP(P, Dphi, rt);
  capd_proof::require_finite_all(P, "P"); capd_proof::require_finite_all(DP, "DP");
  Ret o; o.P = IV(2); o.P[0] = P[0]; o.P[1] = P[2]; o.D = IM(2, 3); int rows[2] = {0, 2};
  for (int a = 0; a < 2; ++a) for (int b = 0; b < 3; ++b) { MpInterval acc(0); for (int j = 0; j < 5; ++j) acc += DP[rows[a]][j] * DLU[j][b]; o.D[a][b] = acc; }
  capd_proof::require_finite_all(o.D, "D(PoL)");
  return o;
}
// D3b: one C^2 return of the lifted box U -> value box P, D (2 x 3) and TRUE second derivatives D2 (2 x 3 x 3) over U,
// by d2(P o L)(U) = d2P(DL(U), DL(U)) + DP . d2L(U). L must be a C^2 map (order 2).
struct Ret2 { IV P; IM D; MpInterval D2[2][3][3]; };
static Ret2 ret2(capd::MpIMap& f, capd::MpIMap& L, const IV& U, const MpInterval& Tstop, int order, double tol) {
  IV um(3); for (int i = 0; i < 3; ++i) um[i] = MpInterval(U[i].mid().leftBound());
  IM DLm(5, 3); IV xm = L(um, DLm); IM DLU(5, 3); capd::MpIHessian HLU(5, 3); L(U, DLU, HLU);
  IV X0 = xm + DLU * (U - um);
  capd_proof::require_finite_all(X0, "lift box (C2)");
  IV c(5); for (int i = 0; i < 5; ++i) c[i] = MpInterval(X0[i].mid().leftBound());
  capd::MpIC2OdeSolver solver(f, order); solver.setAbsoluteTolerance(tol); solver.setRelativeTolerance(tol);
  capd::MpIC2TimeMap tm(solver); capd::MpC2Rect2Set s(c, IV(X0 - c)); MpInterval T = Tstop; tm(T, s);
  IV cS = (IV)s; if (!(cS[1].rightBound() < 0)) throw std::runtime_error("y(Tstop) < 0 not certified (C2)");
  capd::MpICoordinateSection section(5, 1); capd::MpIC2PoincareMap pm(solver, section, capd::poincare::MinusPlus);
  IM Dphi(5, 5); capd::MpIHessian Hphi(5, 5); MpInterval rt; IV P = pm(s, Dphi, Hphi, rt);
  IM DP(5, 5); capd::MpIHessian D2P(5, 5); pm.computeDP(P, Dphi, Hphi, DP, D2P);
  capd_proof::require_finite_all(P, "P (C2)"); capd_proof::require_finite_all(DP, "DP (C2)");
  Ret2 o; o.P = IV(2); o.P[0] = P[0]; o.P[1] = P[2]; o.D = IM(2, 3); int rows[2] = {0, 2};
  for (int a = 0; a < 2; ++a) for (int b = 0; b < 3; ++b) { MpInterval acc(0); for (int j = 0; j < 5; ++j) acc += DP[rows[a]][j] * DLU[j][b]; o.D[a][b] = acc; }
  for (int a = 0; a < 2; ++a) for (int b = 0; b < 3; ++b) for (int cc = b; cc < 3; ++cc) {
    MpInterval acc(0); int i = rows[a];
    for (int j = 0; j < 5; ++j) for (int k = 0; k < 5; ++k) acc += d2(D2P, i, j, k) * DLU[j][b] * DLU[k][cc];
    for (int j = 0; j < 5; ++j) acc += DP[i][j] * d2(HLU, j, b, cc);
    capd_proof::require_finite(acc, "D2(PoL)"); o.D2[a][b][cc] = acc; o.D2[a][cc][b] = acc; }
  capd_proof::require_finite_all(o.D, "D(PoL) (C2)");
  return o;
}
// D5c: one C^2 return of the REGISTERED beta-affine parallelepiped {um + C3 rt : rt in [-r3, r3]} (C3 = [[1,0,z'x],[0,1,z'p],[0,0,1]]),
// lifted as a CAPD doubleton: X0 in xm + B rt + rem, B = mid(DL(um) C3) (5 x 3, padded to 5 x 5), rem = (DL(U) C3 - B) rt (a box).
static Ret2 ret2p(capd::MpIMap& f, capd::MpIMap& L, const IV& um, const IM& C3, const IV& r3, const MpInterval& Tstop, int order, double tol, IV& Uhull) {
  IV rt(3); for (int i = 0; i < 3; ++i) rt[i] = MpInterval(-r3[i].rightBound(), r3[i].rightBound());
  IV U = um + C3 * rt; Uhull = U;
  IM DLm(5, 3); IV xm = L(um, DLm); IM DLU(5, 3); capd::MpIHessian HLU(5, 3); L(U, DLU, HLU);
  IM Bm = DLm * C3; IM B5(5, 5); for (int i = 0; i < 5; ++i) for (int j = 0; j < 3; ++j) B5[i][j] = MpInterval(Bm[i][j].mid().leftBound());
  IM Bt(5, 3); for (int i = 0; i < 5; ++i) for (int j = 0; j < 3; ++j) Bt[i][j] = B5[i][j];
  IV c(5); for (int i = 0; i < 5; ++i) c[i] = MpInterval(xm[i].mid().leftBound());
  IV rem = (xm - c) + (DLU * C3 - Bt) * rt;                 // L(um + C3 rt) - c - B rt, for every rt (mean value), as a box
  IV r0(5); for (int i = 0; i < 3; ++i) r0[i] = rt[i]; r0[3] = MpInterval(0); r0[4] = MpInterval(0);
  capd_proof::require_finite_all(rem, "parallelepiped remainder");
  capd::MpIC2OdeSolver solver(f, order); solver.setAbsoluteTolerance(tol); solver.setRelativeTolerance(tol);
  capd::MpIC2TimeMap tm(solver); capd::MpC2Rect2Set s(c, B5, r0, rem); MpInterval T = Tstop; tm(T, s);
  IV cS = (IV)s; if (!(cS[1].rightBound() < 0)) throw std::runtime_error("y(Tstop) < 0 not certified (C2, ppd)");
  capd::MpICoordinateSection section(5, 1); capd::MpIC2PoincareMap pm(solver, section, capd::poincare::MinusPlus);
  IM Dphi(5, 5); capd::MpIHessian Hphi(5, 5); MpInterval rtt; IV P = pm(s, Dphi, Hphi, rtt);
  IM DP(5, 5); capd::MpIHessian D2P(5, 5); pm.computeDP(P, Dphi, Hphi, DP, D2P);
  capd_proof::require_finite_all(P, "P (C2 ppd)"); capd_proof::require_finite_all(DP, "DP (C2 ppd)");
  Ret2 o; o.P = IV(2); o.P[0] = P[0]; o.P[1] = P[2]; o.D = IM(2, 3); int rows[2] = {0, 2};
  for (int a = 0; a < 2; ++a) for (int b = 0; b < 3; ++b) { MpInterval acc(0); for (int j = 0; j < 5; ++j) acc += DP[rows[a]][j] * DLU[j][b]; o.D[a][b] = acc; }
  for (int a = 0; a < 2; ++a) for (int b = 0; b < 3; ++b) for (int cc = b; cc < 3; ++cc) {
    MpInterval acc(0); int i = rows[a];
    for (int j = 0; j < 5; ++j) for (int k = 0; k < 5; ++k) acc += d2(D2P, i, j, k) * DLU[j][b] * DLU[k][cc];
    for (int j = 0; j < 5; ++j) acc += DP[i][j] * d2(HLU, j, b, cc);
    capd_proof::require_finite(acc, "D2(PoL) ppd"); o.D2[a][b][cc] = acc; o.D2[a][cc][b] = acc; }
  return o;
}
// D5c-C3: one C^3 return of the parallelepiped {um + C3 rt}; TRUE derivatives of P o L over the set: D (2x3), D2 (2x3x3), D3 (2x3x3x3),
// by Faa di Bruno at order 3 from CAPD jets (Taylor coefficients x multi-index factorial = true derivatives).
struct Ret3 { IM D; MpInterval D2[2][3][3]; MpInterval D3[2][3][3][3]; };
template <class J> static MpInterval jd(const J& jet, int i, std::vector<int> ix) {   // true derivative d^|ix| f_i / dx_ix
  std::sort(ix.begin(), ix.end()); capd::vectalg::Multipointer mp(ix.size(), ix.data()); return jet(mp)[i] * MpInterval((double)mp.factorial());
}
static Ret3 ret3p(int order, double tol, const IV& um, const IM& C3, const IV& r3, const MpInterval& Tstop) {
  capd::MpIMap f(mn_vf5, 5, 5, 5, 3); setpar(f); capd::MpIMap L(lift5, 3, 5, 5, 3); setpar(L);
  IV rt(3); for (int i = 0; i < 3; ++i) rt[i] = MpInterval(-r3[i].rightBound(), r3[i].rightBound());
  IV U = um + C3 * rt; IM DLm(5, 3); IV xm = L(um, DLm); IM DLU(5, 3); L(U, DLU);
  capd::MpIMap::JetType JL(5, 3, 3); L(U, JL);                                   // the lift's jet over the hull U
  IM Bm = DLm * C3; IM B5(5, 5); for (int i = 0; i < 5; ++i) for (int j = 0; j < 3; ++j) B5[i][j] = MpInterval(Bm[i][j].mid().leftBound());
  IM Bt(5, 3); for (int i = 0; i < 5; ++i) for (int j = 0; j < 3; ++j) Bt[i][j] = B5[i][j];
  IV c(5); for (int i = 0; i < 5; ++i) c[i] = MpInterval(xm[i].mid().leftBound());
  IV rem = (xm - c) + (DLU * C3 - Bt) * rt; IV r0(5); for (int i = 0; i < 3; ++i) r0[i] = rt[i]; r0[3] = MpInterval(0); r0[4] = MpInterval(0);
  capd::MpICnOdeSolver solver(f, order); solver.setAbsoluteTolerance(tol); solver.setRelativeTolerance(tol);
  capd::MpICnTimeMap tm(solver); capd::MpCnRect2Set s(c, B5, r0, rem, 3); MpInterval T = Tstop; tm(T, s);
  IV cS = (IV)s; if (!(cS[1].rightBound() < 0)) throw std::runtime_error("y(Tstop) < 0 not certified (C3)");
  capd::MpICoordinateSection section(5, 1); capd::MpICnPoincareMap pm(solver, section, capd::poincare::MinusPlus);
  capd::MpCnRect2Set::JetType phi(5, 3); MpInterval rtt; IV P = pm(s, phi, rtt); capd::MpCnRect2Set::JetType JP = pm.computeDP(phi);
  capd_proof::require_finite_all(P, "P (C3)");
  Ret3 o; o.D = IM(2, 3); int rows[2] = {0, 2};
  auto Lj = [&](int j, std::vector<int> ix) { return jd(JL, j, ix); };
  for (int a = 0; a < 2; ++a) { int i = rows[a];
    for (int b = 0; b < 3; ++b) { MpInterval acc(0); for (int j = 0; j < 5; ++j) acc += jd(JP, i, {j}) * Lj(j, {b}); o.D[a][b] = acc; }
    for (int b = 0; b < 3; ++b) for (int cc = 0; cc < 3; ++cc) { MpInterval acc(0);
      for (int j = 0; j < 5; ++j) for (int k = 0; k < 5; ++k) acc += jd(JP, i, {j, k}) * Lj(j, {b}) * Lj(k, {cc});
      for (int j = 0; j < 5; ++j) acc += jd(JP, i, {j}) * Lj(j, {b, cc}); o.D2[a][b][cc] = acc; }
    for (int b = 0; b < 3; ++b) for (int cc = 0; cc < 3; ++cc) for (int d = 0; d < 3; ++d) { MpInterval acc(0);
      for (int j = 0; j < 5; ++j) for (int k = 0; k < 5; ++k) for (int l = 0; l < 5; ++l) acc += jd(JP, i, {j, k, l}) * Lj(j, {b}) * Lj(k, {cc}) * Lj(l, {d});
      for (int j = 0; j < 5; ++j) for (int k = 0; k < 5; ++k) acc += jd(JP, i, {j, k}) * (Lj(j, {b, cc}) * Lj(k, {d}) + Lj(j, {b, d}) * Lj(k, {cc}) + Lj(j, {cc, d}) * Lj(k, {b}));
      for (int j = 0; j < 5; ++j) acc += jd(JP, i, {j}) * Lj(j, {b, cc, d});
      capd_proof::require_finite(acc, "D3(PoL)"); o.D3[a][b][cc][d] = acc; } }
  return o;
}
static MpInterval isect(const MpInterval& a, const MpInterval& b) {   // intersection of two rigorous enclosures; empty = a bug
  R lo = a.leftBound() > b.leftBound() ? a.leftBound() : b.leftBound(), hi = a.rightBound() < b.rightBound() ? a.rightBound() : b.rightBound();
  if (lo > hi) throw std::runtime_error("EMPTY intersection of two rigorous enclosures (a bug)"); return MpInterval(lo, hi);
}
static std::string wd(const MpInterval& x) { R w = x.rightBound() - x.leftBound(); char* t = nullptr; mpfr_asprintf(&t, "%.2Re", w.*RepAccess::rep); std::string o(t); mpfr_free_str(t); return o; }
static MpInterval absmax(const MpInterval& a) { R l = a.leftBound(), h = a.rightBound(); if (l < 0) l = -l; if (h < 0) h = -h; return MpInterval(l > h ? l : h); }
static int run_fpw(int argc, char** argv) {
  // PARAMETRIC centre: zhat(beta) = zbar + ct (beta - bm), ct = a float estimate of c'. Then, along the path (zhat(beta), beta),
  // G(zhat(beta), beta) = G0 + D_tau G * (beta - bm) with D_tau G = D_z G ct + d_beta G - ct (mean value over the derivative pass),
  // so Y = |A G0| + |A D_tau G| w/2 keeps the beta-correlation that a box evaluation loses (D3, first attempt).
  if (argc < 12) { std::cerr << "usage: r1_dev fpw Tstop xbar pxbar b0 b1 r ctx ctp order tol [form=plain|mv|both]   (zbar = fixed point at bm = (b0+b1)/2)\n"; return 2; }
  std::string form = argc > 12 ? argv[12] : "plain";
  if (form != "plain" && form != "mv" && form != "both") { std::cerr << "form must be plain, mv or both\n"; return 2; }
  MpInterval Tstop = Qs(argv[2]), xb = Qs(argv[3]), pb = Qs(argv[4]), B(Qs(argv[5]).leftBound(), Qs(argv[6]).rightBound()), r = Qs(argv[7]);
  MpInterval ctx = Qs(argv[8]), ctp = Qs(argv[9]); int order = std::stoi(argv[10]); double tol = std::stod(argv[11]);
  MpInterval bm(B.mid().leftBound()), hw = (B - bm); hw = absmax(hw);           // half-width of the beta interval
  capd::MpIMap f(mn_vf5, 5, 5, 5); setpar(f); capd::MpIMap L(lift5, 3, 5, 5, 2); setpar(L);
  IV Upt(3); Upt[0] = xb; Upt[1] = pb; Upt[2] = bm;                               // thin point (zbar, bm)
  MpInterval Rr = r + absmax(ctx) * hw; { MpInterval R2 = r + absmax(ctp) * hw; if (R2.rightBound() > Rr.rightBound()) Rr = R2; }
  MpInterval RR(-Rr.rightBound(), Rr.rightBound());
  IV Ub(3); Ub[0] = xb + RR; Ub[1] = pb + RR; Ub[2] = B;                           // contains zhat(beta) + [-r, r]^2 for all beta in B
  Ret a = ret1(f, L, Upt, Tstop, order, tol); Ret b;
  if (form == "plain") b = ret1(f, L, Ub, Tstop, order, tol);    // D3: the C^1 box enclosure of D over Ub
  else {                                                         // D3b: one C^2 pass over Ub gives the plain D(Ub) and D2(Ub)
    Ret2 q = ret2(f, L, Ub, Tstop, order, tol); IV Dl = Ub - Upt;  // offsets u - um, um in the thin centre Upt
    b.P = q.P; b.D = IM(2, 3);
    for (int i = 0; i < 2; ++i) for (int j = 0; j < 3; ++j) {
      MpInterval mv = a.D[i][j]; for (int c = 0; c < 3; ++c) mv += q.D2[i][j][c] * Dl[c];   // mean-value form
      MpInterval use = form == "mv" ? mv : isect(q.D[i][j], mv);
      std::printf("DFORM %d %d plain %s mv %s used %s\n", i, j, wd(q.D[i][j]).c_str(), wd(mv).c_str(), wd(use).c_str());
      b.D[i][j] = use; }
    for (int i = 0; i < 2; ++i) for (int j = 0; j < 3; ++j) for (int c = j; c < 3; ++c) std::printf("D2BOX %d %d %d %s\n", i, j, c, e(q.D2[i][j][c]).c_str());
  }
  IV G0(2); G0[0] = a.P[0] - xb; G0[1] = a.P[1] - pb;
  IM DG(2, 2); for (int i = 0; i < 2; ++i) for (int j = 0; j < 2; ++j) DG[i][j] = b.D[i][j] - (i == j ? MpInterval(1) : MpInterval(0));
  IV DtG(2); DtG[0] = DG[0][0] * ctx + DG[0][1] * ctp + b.D[0][2]; DtG[1] = DG[1][0] * ctx + DG[1][1] * ctp + b.D[1][2];
  MpInterval m00(DG[0][0].mid().leftBound()), m01(DG[0][1].mid().leftBound()), m10(DG[1][0].mid().leftBound()), m11(DG[1][1].mid().leftBound());
  MpInterval det = m00 * m11 - m01 * m10; IM A(2, 2); A[0][0] = m11 / det; A[0][1] = -m01 / det; A[1][0] = -m10 / det; A[1][1] = m00 / det;
  IV AG0 = A * G0, ADt = A * DtG; IM ADG = A * DG; IM I_ADG(2, 2);
  for (int i = 0; i < 2; ++i) for (int j = 0; j < 2; ++j) I_ADG[i][j] = (i == j ? MpInterval(1) : MpInterval(0)) - ADG[i][j];
  MpInterval Y(0); for (int i = 0; i < 2; ++i) { MpInterval yi = absmax(AG0[i]) + absmax(ADt[i]) * hw; if (yi.rightBound() > Y.rightBound()) Y = MpInterval(yi.rightBound()); }
  MpInterval Z(0); for (int i = 0; i < 2; ++i) { MpInterval row = absmax(I_ADG[i][0]) + absmax(I_ADG[i][1]); if (row.rightBound() > Z.rightBound()) Z = MpInterval(row.rightBound()); }
  MpInterval marg = Z * r - r + Y; bool ok = Z.rightBound() < 1 && marg.rightBound() < 0;
  MpInterval d = DG[0][0] * DG[1][1] - DG[0][1] * DG[1][0];
  if (d.contains(MpInterval(0))) throw std::runtime_error("D_z G singular on the ball");
  MpInterval g0 = b.D[0][2], g1 = b.D[1][2];
  MpInterval cx = -(DG[1][1] * g0 - DG[0][1] * g1) / d, cp = -(-DG[1][0] * g0 + DG[0][0] * g1) / d;
  std::printf("FPW form %s beta [%s] r %s R %s\n", form.c_str(), e(B).c_str(), e(r).c_str(), e(Rr).c_str());
  std::printf("G0 %s %s\nDtauG %s %s\n", e(G0[0]).c_str(), e(G0[1]).c_str(), e(DtG[0]).c_str(), e(DtG[1]).c_str());
  std::printf("KRAWCZYK Y %s Z %s margin %s -> %s\n", e(Y).c_str(), e(Z).c_str(), e(marg).c_str(), ok ? "CERTIFIED (for every beta in B a unique fixed point in zhat(beta) + [-r,r]^2)" : "FAIL");
  std::printf("CPRIME x %s\nCPRIME px %s\n", e(cx).c_str(), e(cp).c_str());
  return ok ? 0 : 3;
}
// ---- D4: the route-1 lemma hypotheses (K1)-(K4) and the bounds H_beta, H_uu, H_ubeta (ROUTE1_LEMMA_DRAFT §2-3) ----
static MpInterval Qd(std::string s) {   // exact decimal "[-]i.f[e[+-]k]" (or a rational) -> outward-rounded interval
  if (s.find('.') == std::string::npos && s.find('e') == std::string::npos && s.find('E') == std::string::npos) return Qs(s);
  int ex = 0; size_t ep = s.find_first_of("eE"); if (ep != std::string::npos) { ex = std::stoi(s.substr(ep + 1)); s = s.substr(0, ep); }
  bool neg = !s.empty() && s[0] == '-'; if (neg || (!s.empty() && s[0] == '+')) s = s.substr(1);
  size_t dp = s.find('.'); std::string ip = s.substr(0, dp), fp = dp == std::string::npos ? "" : s.substr(dp + 1);
  std::string num = ip + fp; int den = (int)fp.size() - ex; while (num.size() > 1 && num[0] == '0') num = num.substr(1);
  std::string q = (neg ? "-" : "") + num; if (den > 0) q += "/1" + std::string(den, '0'); else if (den < 0) q += std::string(-den, '0');
  return Qs(q);
}
static MpInterval up(const MpInterval& x) { return MpInterval(absmax(x).rightBound()); }   // thin upper bound of |x|
static int run_lem(int argc, char** argv) {
  if (argc < 17) { std::cerr << "usage: r1_dev lem Tstop xbar pxbar b0 b1 r ctx ctp T00 T01 T10 T11 delta order tol\n"; return 2; }
  MpInterval Tstop = Qs(argv[2]), xb = Qd(argv[3]), pb = Qd(argv[4]), B(Qd(argv[5]).leftBound(), Qd(argv[6]).rightBound()), r = Qd(argv[7]);
  MpInterval ctx = Qd(argv[8]), ctp = Qd(argv[9]); IM T(2, 2); T[0][0] = Qd(argv[10]); T[0][1] = Qd(argv[11]); T[1][0] = Qd(argv[12]); T[1][1] = Qd(argv[13]);
  MpInterval delta = Qd(argv[14]); int order = std::stoi(argv[15]); double tol = std::stod(argv[16]);
  MpInterval bm(B.mid().leftBound()), hw = absmax(B - bm);
  MpInterval dT = T[0][0] * T[1][1] - T[0][1] * T[1][0]; if (dT.contains(MpInterval(0))) throw std::runtime_error("T singular");
  IM Ti(2, 2); Ti[0][0] = T[1][1] / dT; Ti[0][1] = -T[0][1] / dT; Ti[1][0] = -T[1][0] / dT; Ti[1][1] = T[0][0] / dT;
  capd::MpIMap f(mn_vf5, 5, 5, 5); setpar(f); capd::MpIMap L(lift5, 3, 5, 5, 2); setpar(L);
  // Z in w-coordinates: {w_beta + T z : z in [-delta, delta]^2, beta in B}, with w_beta in zhat(beta) + [-r, r]^2 (certified below)
  MpInterval Rx = r + absmax(ctx) * hw + (absmax(T[0][0]) + absmax(T[0][1])) * delta, Rp = r + absmax(ctp) * hw + (absmax(T[1][0]) + absmax(T[1][1])) * delta;
  IV U(3); U[0] = xb + MpInterval(-Rx.rightBound(), Rx.rightBound()); U[1] = pb + MpInterval(-Rp.rightBound(), Rp.rightBound()); U[2] = B;
  IV Upt(3); Upt[0] = xb; Upt[1] = pb; Upt[2] = bm;
  bool ppd = argc > 17 && std::string(argv[17]) == "ppd";      // D5c: Z as the registered beta-affine parallelepiped
  IM C3(3, 3); C3[0][0] = 1; C3[1][1] = 1; C3[2][2] = 1; C3[0][2] = ctx; C3[1][2] = ctp; IV rtp(3);
  { MpInterval qx = r + (absmax(T[0][0]) + absmax(T[0][1])) * delta, qp = r + (absmax(T[1][0]) + absmax(T[1][1])) * delta;
    rtp[0] = MpInterval(-qx.rightBound(), qx.rightBound()); rtp[1] = MpInterval(-qp.rightBound(), qp.rightBound()); rtp[2] = MpInterval(-hw.rightBound(), hw.rightBound()); }
  Ret a = ret1(f, L, Upt, Tstop, order, tol); Ret2 q; IV Uh;
  if (ppd) { IV r3(3); for (int i = 0; i < 3; ++i) r3[i] = MpInterval(rtp[i].rightBound()); q = ret2p(f, L, Upt, C3, r3, Tstop, order, tol, Uh); std::printf("LEM SET parallelepiped\n"); }
  else q = ret2(f, L, U, Tstop, order, tol);
  IV Dl = U - Upt;
  IM D(2, 3);   // A3(b): the intersection of the plain C2-pass enclosure and the mean-value form
  for (int i = 0; i < 2; ++i) for (int j = 0; j < 3; ++j) {
    MpInterval mv = a.D[i][j];
    if (ppd) { for (int fc = 0; fc < 3; ++fc) { MpInterval g(0); for (int c = 0; c < 3; ++c) g += q.D2[i][j][c] * C3[c][fc]; mv += g * rtp[fc]; } }
    else for (int c = 0; c < 3; ++c) mv += q.D2[i][j][c] * Dl[c];
    D[i][j] = isect(q.D[i][j], mv); std::printf("DFORM %d %d plain %s mv %s used %s\n", i, j, wd(q.D[i][j]).c_str(), wd(mv).c_str(), wd(D[i][j]).c_str()); }
  // (i) the parametric fixed point on zhat(beta) + [-r, r]^2 (derivative over U, a superset of the ball: valid, only wider)
  IV G0(2); G0[0] = a.P[0] - xb; G0[1] = a.P[1] - pb;
  IM DG(2, 2); for (int i = 0; i < 2; ++i) for (int j = 0; j < 2; ++j) DG[i][j] = D[i][j] - (i == j ? MpInterval(1) : MpInterval(0));
  IV DtG(2); for (int i = 0; i < 2; ++i) DtG[i] = DG[i][0] * ctx + DG[i][1] * ctp + D[i][2];
  MpInterval m00(DG[0][0].mid().leftBound()), m01(DG[0][1].mid().leftBound()), m10(DG[1][0].mid().leftBound()), m11(DG[1][1].mid().leftBound());
  MpInterval det = m00 * m11 - m01 * m10; IM A(2, 2); A[0][0] = m11 / det; A[0][1] = -m01 / det; A[1][0] = -m10 / det; A[1][1] = m00 / det;
  IV AG0 = A * G0, ADt = A * DtG; IM ADG = A * DG;
  MpInterval Y(0), Zk(0);
  for (int i = 0; i < 2; ++i) { MpInterval yi = absmax(AG0[i]) + absmax(ADt[i]) * hw; if (yi.rightBound() > Y.rightBound()) Y = MpInterval(yi.rightBound());
    MpInterval row = absmax((i == 0 ? MpInterval(1) : MpInterval(0)) - ADG[i][0]) + absmax((i == 1 ? MpInterval(1) : MpInterval(0)) - ADG[i][1]);
    if (row.rightBound() > Zk.rightBound()) Zk = MpInterval(row.rightBound()); }
  MpInterval marg = Zk * r - r + Y; bool fpok = Zk.rightBound() < 1 && marg.rightBound() < 0;
  MpInterval dd = DG[0][0] * DG[1][1] - DG[0][1] * DG[1][0]; if (dd.contains(MpInterval(0))) throw std::runtime_error("D_z G singular on U");
  IV cp(2); cp[0] = -(DG[1][1] * D[0][2] - DG[0][1] * D[1][2]) / dd; cp[1] = -(-DG[1][0] * D[0][2] + DG[0][0] * D[1][2]) / dd;
  std::printf("LEM beta [%s] r %s delta %s Ux %s Upx %s\n", e(B).c_str(), e(r).c_str(), e(delta).c_str(), e(U[0]).c_str(), e(U[1]).c_str());
  std::printf("FIXEDPOINT Y %s Z %s margin %s -> %s\n", e(Y).c_str(), e(Zk).c_str(), e(marg).c_str(), fpok ? "CERTIFIED" : "FAIL");
  std::printf("CPRIME x %s\nCPRIME px %s\n", e(cp[0]).c_str(), e(cp[1]).c_str());
  // (ii) frame derivatives of F_beta(z) = T^-1 (P(w_beta + T z, beta) - w_beta) over Z; u = 0, s = 1
  IM Dw(2, 2); for (int i = 0; i < 2; ++i) for (int j = 0; j < 2; ++j) Dw[i][j] = D[i][j];
  IM Fz = Ti * Dw * T;
  auto fbeta = [&](const IM& DD) { IV v(2); for (int i = 0; i < 2; ++i) v[i] = DD[i][2] + (DD[i][0] - (i == 0 ? MpInterval(1) : MpInterval(0))) * cp[0] + (DD[i][1] - (i == 1 ? MpInterval(1) : MpInterval(0))) * cp[1]; return IV(Ti * v); };
  IM Dmv(2, 3); for (int i = 0; i < 2; ++i) for (int j = 0; j < 3; ++j) { MpInterval mv = a.D[i][j];
    if (ppd) { for (int fc = 0; fc < 3; ++fc) { MpInterval g(0); for (int c = 0; c < 3; ++c) g += q.D2[i][j][c] * C3[c][fc]; mv += g * rtp[fc]; } }
    else for (int c = 0; c < 3; ++c) mv += q.D2[i][j][c] * Dl[c];
    Dmv[i][j] = mv; }
  IV FbP = fbeta(q.D), FbM = fbeta(Dmv), Fb = fbeta(D);   // A3 forms: plain, mean-value, and from the intersected D
  MpInterval Fzz[2][2][2], Fzb[2][2];
  for (int i = 0; i < 2; ++i) for (int j = 0; j < 2; ++j) {
    MpInterval sb(0); for (int al = 0; al < 2; ++al) for (int b = 0; b < 2; ++b) { MpInterval t = q.D2[al][b][2]; for (int c = 0; c < 2; ++c) t += q.D2[al][b][c] * cp[c]; sb += Ti[i][al] * t * T[b][j]; }
    Fzb[i][j] = sb;
    for (int k = 0; k < 2; ++k) { MpInterval s2(0); for (int al = 0; al < 2; ++al) for (int b = 0; b < 2; ++b) for (int c = 0; c < 2; ++c) s2 += Ti[i][al] * q.D2[al][b][c] * T[b][j] * T[c][k]; Fzz[i][j][k] = s2; } }
  // A4: the identity-based third enclosure of F_beta. (a) F(0, beta) = T^-1 (P(w_beta, beta) - w_beta) = 0 for every beta in B,
  // since w_beta is the fixed point (certified above), so d_beta F(0, beta) = 0 and F_beta(z, beta) = int_0^1 F_zbeta(tz, beta) z dt.
  // The CHECK (can fail): the enclosure of F(0, beta) over B, T^-1 (G0 + DtG (beta - bm) + DG [-r, r]^2), must contain 0.
  { IV Gs(2); MpInterval rr(-r.rightBound(), r.rightBound()), bb = B - bm;
    for (int i = 0; i < 2; ++i) Gs[i] = G0[i] + DtG[i] * bb + DG[i][0] * rr + DG[i][1] * rr;
    IV F0 = Ti * Gs; bool z0 = F0[0].contains(MpInterval(0)) && F0[1].contains(MpInterval(0));
    std::printf("A4 F(0,beta) u %s s %s -> %s\n", e(F0[0]).c_str(), e(F0[1]).c_str(), z0 ? "CONTAINS 0" : "EXCLUDES 0");
    if (!fpok || !z0) { std::printf("A4 CHECK FAIL: the identity F(0, beta) = 0 is not supported; RESULT lem INVALID\n"); return 4; }
    { MpInterval pl = Qs("1/100000"); bool pz = (F0[0] + pl).contains(MpInterval(0)) || (F0[1] + pl).contains(MpInterval(0));   // must-fail plant (the Bridge, for A5)
      std::printf("A4 PLANT F(0,beta) + 1e-5 -> %s\n", pz ? "CONTAINS 0 (the check cannot fail at this width: INVALID)" : "EXCLUDES 0 (the check can fail: OK)");
      if (pz) { std::printf("RESULT lem INVALID (A4 plant)\n"); return 4; } }
    MpInterval dl(-delta.rightBound(), delta.rightBound());
    for (int i = 0; i < 2; ++i) { MpInterval id = (Fzb[i][0] + Fzb[i][1]) * dl;   // (b) |F_beta^i| <= sum_j ||F^i_{z_j beta}|| delta
      MpInterval used = isect(isect(FbP[i], FbM[i]), id);                          // intersected with BOTH A3 forms; empty = INVALID (throws)
      std::printf("A4 F_beta %s plain %s mv %s identity %s used %s\n", i == 0 ? "u" : "s", wd(FbP[i]).c_str(), wd(FbM[i]).c_str(), wd(id).c_str(), wd(used).c_str());
      Fb[i] = used; } }
  // (K4) finiteness, fails closed
  capd_proof::require_finite_all(Fz, "F_z"); capd_proof::require_finite_all(Fb, "F_beta"); capd_proof::require_finite_all(cp, "c'");
  for (int i = 0; i < 2; ++i) for (int j = 0; j < 2; ++j) { capd_proof::require_finite(Fzb[i][j], "F_zbeta"); for (int k = 0; k < 2; ++k) capd_proof::require_finite(Fzz[i][j][k], "F_zz"); }
  const char* nm[2] = {"u", "s"};
  for (int i = 0; i < 2; ++i) for (int j = 0; j < 2; ++j) std::printf("F_z %s_%s %s\n", nm[i], nm[j], e(Fz[i][j]).c_str());
  for (int i = 0; i < 2; ++i) std::printf("F_beta %s %s\n", nm[i], e(Fb[i]).c_str());
  for (int i = 0; i < 2; ++i) for (int j = 0; j < 2; ++j) for (int k = j; k < 2; ++k) std::printf("F_zz %s_%s%s %s\n", nm[i], nm[j], nm[k], e(Fzz[i][j][k]).c_str());
  for (int i = 0; i < 2; ++i) for (int j = 0; j < 2; ++j) std::printf("F_zbeta %s_%sbeta %s\n", nm[i], nm[j], e(Fzb[i][j]).c_str());
  // first-order bounds and (K1)-(K3)
  MpInterval av(Fz[0][0].leftBound()), Av = up(Fz[0][0]), bv = up(Fz[0][1]), cv = up(Fz[1][0]), dv = up(Fz[1][1]);
  if (!(av.leftBound() > 0) || !(dv.rightBound() < 1)) { std::printf("K1 FAIL (a <= 0 or d >= 1)\n"); return 3; }
  MpInterval Lv = up(2 * cv / (1 - dv));                         // L := 2c/(1-d): then nu = (1+d)/2 < 1 and c <= L(mu - d) when mu > 1
  MpInterval mu(MpInterval(av - bv * Lv).leftBound());
  MpInterval kap = up(dv + Lv * bv), nu = up(cv / Lv + dv);
  bool K1 = Lv.rightBound() <= 1 && Lv.leftBound() > 0 && mu.leftBound() > 1 && (cv + dv * Lv).rightBound() <= (Lv * mu).leftBound() && nu.rightBound() < 1;
  bool K2 = kap.rightBound() < 1, K3 = kap.rightBound() < (mu * mu).leftBound() && kap.rightBound() < mu.leftBound();
  MpInterval dstar(MpInterval(delta / (Av + bv * Lv)).leftBound());
  std::printf("BOUNDS a %s A %s b %s c %s d %s\n", e(av).c_str(), e(Av).c_str(), e(bv).c_str(), e(cv).c_str(), e(dv).c_str());
  std::printf("K L %s mu %s nu %s kappa %s deltastar %s\n", e(Lv).c_str(), e(mu).c_str(), e(nu).c_str(), e(kap).c_str(), e(dstar).c_str());
  std::printf("K1 %s K2 %s K3 %s K4 OK (all finite)\n", K1 ? "OK" : "FAIL", K2 ? "OK" : "FAIL", K3 ? "OK" : "FAIL");
  if (!(K1 && K2 && K3 && fpok)) { std::printf("RESULT lem FAIL\n"); return 3; }
  // the lemma's bounds (§3 b-d), all upper bounds
  MpInterval FsB = up(Fb[1]), FuB = up(Fb[0]);
  MpInterval Fsuu = up(Fzz[1][0][0]), Fsus = up(Fzz[1][0][1]), Fsss = up(Fzz[1][1][1]), Fuuu = up(Fzz[0][0][0]), Fuus = up(Fzz[0][0][1]), Fuss = up(Fzz[0][1][1]);
  MpInterval Fsub = up(Fzb[1][0]), Fssb = up(Fzb[1][1]), Fuub = up(Fzb[0][0]), Fusb = up(Fzb[0][1]);
  MpInterval Qb = FsB + Lv * FuB, Hb = up(Qb / (1 - kap));
  MpInterval Quu = Fsuu + 2 * Lv * Fsus + Lv * Lv * Fsss + Lv * (Fuuu + 2 * Lv * Fuus + Lv * Lv * Fuss), Huu = up(Quu / (mu * mu - kap));
  MpInterval Gb = FuB + bv * Hb;
  MpInterval Qub = Fsub + Hb * Fsus + Lv * Fssb + Lv * Hb * Fsss + Huu * Gb * (Av + bv * Lv) + Lv * (Fuub + Hb * Fuus + Lv * Fusb + Lv * Hb * Fuss), Hub = up(Qub / (mu - kap));
  std::printf("Q beta %s uu %s ubeta %s\n", e(up(Qb)).c_str(), e(up(Quu)).c_str(), e(up(Qub)).c_str());
  std::printf("H beta %s uu %s ubeta %s\n", e(Hb).c_str(), e(Huu).c_str(), e(Hub).c_str());
  std::printf("RESULT lem OK (K1-K4 hold on Z; the bounds hold on D = [-deltastar, deltastar] x B)\n");
  return 0;
}
// ---- D5: the beta-uniform R-symmetric half BVP, X'(beta) (so s'), and [t'] (ROUTE1_LEMMA_DRAFT §4). Development only. ----
struct Spec5 { std::map<std::string, std::vector<std::string>> kv;
  const std::vector<std::string>& v(const std::string& k) const { auto it = kv.find(k); if (it == kv.end()) throw std::runtime_error("spec: missing " + k); return it->second; }
  MpInterval q(const std::string& k, int i = 0) const { return Qd(v(k).at(i)); } };
static Spec5 readspec5(const char* fn) { Spec5 S; std::ifstream in(fn); if (!in) throw std::runtime_error("cannot open spec"); std::string ln;
  while (std::getline(in, ln)) { std::istringstream is(ln); std::string k, t; if (!(is >> k) || k[0] == '#') continue; while (is >> t) S.kv[k].push_back(t); } return S; }
static MpInterval symI(const MpInterval& r) { return MpInterval(-r.rightBound(), r.rightBound()); }
static IM approxInv(const IM& M0) {   // Gauss-Jordan with partial pivoting on midpoints (an approximate inverse; rigour not needed)
  int n = M0.numberOfRows(); std::vector<std::vector<MpInterval>> a(n, std::vector<MpInterval>(2 * n));
  for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) { a[i][j] = MpInterval(M0[i][j].mid().leftBound()); a[i][n + j] = MpInterval(i == j ? 1 : 0); }
  for (int c = 0; c < n; ++c) { int p = c; for (int i = c + 1; i < n; ++i) if (absmax(a[i][c]).rightBound() > absmax(a[p][c]).rightBound()) p = i;
    std::swap(a[c], a[p]); MpInterval piv = a[c][c]; if (piv.contains(MpInterval(0))) throw std::runtime_error("approxInv: singular midpoint matrix");
    for (int j = 0; j < 2 * n; ++j) a[c][j] = MpInterval((a[c][j] / piv).mid().leftBound());
    for (int i = 0; i < n; ++i) if (i != c) { MpInterval fct = a[i][c]; if (fct.leftBound() == 0 && fct.rightBound() == 0) continue;
      for (int j = 0; j < 2 * n; ++j) a[i][j] = MpInterval((a[i][j] - fct * a[c][j]).mid().leftBound()); } }
  IM A(n, n); for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) A[i][j] = a[i][n + j]; return A;
}
// componentwise Krawczyk: Y + |I - A DF| r < r ?  (Y, r: upper bounds)
static bool kraw_vec(const IV& Y, const IM& Zm, const IV& r, IV& lhs) { int n = Y.dimension(); bool ok = true; lhs = IV(n);
  for (int i = 0; i < n; ++i) { MpInterval s = Y[i]; for (int j = 0; j < n; ++j) s += Zm[i][j] * r[j]; lhs[i] = MpInterval(s.rightBound()); if (!(s.rightBound() < r[i].leftBound())) ok = false; } return ok; }
static IM absM(const IM& M) { IM o(M.numberOfRows(), M.numberOfColumns()); for (int i = 0; i < (int)M.numberOfRows(); ++i) for (int j = 0; j < (int)M.numberOfColumns(); ++j) o[i][j] = up(M[i][j]); return o; }
static IV absV(const IV& v) { IV o(v.dimension()); for (int i = 0; i < (int)v.dimension(); ++i) o[i] = up(v[i]); return o; }
struct Node5 { Ret thin; Ret2 box; IV U, Upt; IM D; };   // D (2 x 3) = A3 intersection over the node set
static Node5 node5(capd::MpIMap& f, capd::MpIMap& L, const IV& Upt, const IV& U, const MpInterval& Ts, int order, double tol, const std::string& tag) {
  Node5 o; o.Upt = Upt; o.U = U; o.thin = ret1(f, L, Upt, Ts, order, tol); o.box = ret2(f, L, U, Ts, order, tol); IV Dl = U - Upt; o.D = IM(2, 3);
  for (int i = 0; i < 2; ++i) for (int j = 0; j < 3; ++j) { MpInterval mv = o.thin.D[i][j]; for (int c = 0; c < 3; ++c) mv += o.box.D2[i][j][c] * Dl[c];
    o.D[i][j] = isect(o.box.D[i][j], mv); std::printf("DFORM %s %d %d plain %s mv %s used %s\n", tag.c_str(), i, j, wd(o.box.D[i][j]).c_str(), wd(mv).c_str(), wd(o.D[i][j]).c_str()); }
  std::fflush(stdout); return o;
}
static Node5 node5p(capd::MpIMap& f, capd::MpIMap& L, const IV& um, const IM& C3, const IV& r3, const MpInterval& Ts, int order, double tol, const std::string& tag) {
  Node5 o; o.Upt = um; o.thin = ret1(f, L, um, Ts, order, tol); IV Uh; o.box = ret2p(f, L, um, C3, r3, Ts, order, tol, Uh); o.U = Uh; o.D = IM(2, 3);
  IV rt(3); for (int i = 0; i < 3; ++i) rt[i] = MpInterval(-r3[i].rightBound(), r3[i].rightBound());
  for (int i = 0; i < 2; ++i) for (int j = 0; j < 3; ++j) { MpInterval mv = o.thin.D[i][j];
    for (int fc = 0; fc < 3; ++fc) { MpInterval g(0); for (int c = 0; c < 3; ++c) g += o.box.D2[i][j][c] * C3[c][fc]; mv += g * rt[fc]; }
    o.D[i][j] = isect(o.box.D[i][j], mv); std::printf("DFORM %s %d %d plain %s mv %s used %s\n", tag.c_str(), i, j, wd(o.box.D[i][j]).c_str(), wd(mv).c_str(), wd(o.D[i][j]).c_str()); }
  std::fflush(stdout); return o;
}
static IM Dw(const IM& D) { IM o(2, 2); for (int i = 0; i < 2; ++i) for (int j = 0; j < 2; ++j) o[i][j] = D[i][j]; return o; }
static IV Db(const IM& D) { IV o(2); o[0] = D[0][2]; o[1] = D[1][2]; return o; }
static IV col(const IM& T, int j) { IV o(2); o[0] = T[0][j]; o[1] = T[1][j]; return o; }
static IV v2(const MpInterval& a, const MpInterval& b) { IV o(2); o[0] = a; o[1] = b; return o; }
static int run_bvp5(int argc, char** argv) {
  if (argc < 3) { std::cerr << "usage: r1_dev bvp spec\n"; return 2; }
  Spec5 S = readspec5(argv[2]); int order = std::stoi(S.v("order")[0]); double tol = std::stod(S.v("tol")[0]); int m = std::stoi(S.v("m")[0]); int N = 2 * m - 1;
  MpInterval B(S.q("b0").leftBound(), S.q("b1").rightBound()), bm(B.mid().leftBound()), hw = absmax(B - bm), Bo = B - bm;
  IM T(2, 2); for (int i = 0; i < 4; ++i) T[i / 2][i % 2] = S.q("T", i);
  MpInterval dT = T[0][0] * T[1][1] - T[0][1] * T[1][0]; IM Ti(2, 2); Ti[0][0] = T[1][1] / dT; Ti[0][1] = -T[0][1] / dT; Ti[1][0] = -T[1][0] / dT; Ti[1][1] = T[0][0] / dT;
  MpInterval Lc = S.q("L"), Hb = S.q("Hbeta"), Huu = S.q("Huu"), Hub = S.q("Hubeta"), dstar = S.q("deltastar"), rlem = S.q("rlem");
  MpInterval xb = S.q("xbar"), pb = S.q("pxbar"), ctx = S.q("ctx"), ctp = S.q("ctp"), Tfp = S.q("Tfp");
  MpInterval ub = S.q("ubar"), upr = S.q("uprime"); std::vector<IV> zb(m), zp(m); std::vector<MpInterval> ts(m);
  for (int i = 1; i < m; ++i) { zb[i] = v2(S.q("z", 2 * (i - 1)), S.q("z", 2 * (i - 1) + 1)); zp[i] = v2(S.q("zprime", 2 * (i - 1)), S.q("zprime", 2 * (i - 1) + 1)); }
  for (int i = 0; i < m; ++i) ts[i] = S.q("tstop", i);
  capd::MpIMap f(mn_vf5, 5, 5, 5); setpar(f); capd::MpIMap Lf(lift5, 3, 5, 5, 2); setpar(Lf);
  IM I2(2, 2); I2[0][0] = 1; I2[1][1] = 1; IV ctv = v2(ctx, ctp);
  // ---- stage 0: the parametric fixed point in FRAME coordinates, w_beta in zhat(beta) + T([-ru, ru] x [-rs, rs])
  IV Upt0(3); Upt0[0] = xb; Upt0[1] = pb; Upt0[2] = bm;
  Ret a0 = ret1(f, Lf, Upt0, Tfp, order, tol); IV G0 = v2(a0.P[0] - xb, a0.P[1] - pb);
  IM A0 = approxInv(Ti * (Dw(a0.D) - I2) * T);
  IV Ye = absV(A0 * (Ti * G0)) + absV(A0 * (Ti * ((Dw(a0.D) - I2) * ctv + Db(a0.D)))) * hw;
  IV rfp(2); for (int i = 0; i < 2; ++i) rfp[i] = MpInterval((Ye[i] * 4 + MpInterval(1e-30)).rightBound());
  IV ef = v2(symI(rfp[0]), symI(rfp[1])), Tef = T * ef;
  IV U0(3); U0[0] = xb + ctx * Bo + Tef[0]; U0[1] = pb + ctp * Bo + Tef[1]; U0[2] = B;
  Node5 n0 = node5(f, Lf, Upt0, U0, Tfp, order, tol, "fp");
  IM DGf = Ti * (Dw(n0.D) - I2) * T; IV DtGf = Ti * ((Dw(n0.D) - I2) * ctv + Db(n0.D));
  IV Yf = absV(A0 * (Ti * G0)) + absV(A0 * DtGf) * hw; IM Zf = absM(IM(I2 - A0 * DGf)); IV lf; bool fpok = kraw_vec(Yf, Zf, rfp, lf);
  IM DG = Dw(n0.D) - I2; MpInterval dd = DG[0][0] * DG[1][1] - DG[0][1] * DG[1][0]; if (dd.contains(MpInterval(0))) throw std::runtime_error("fp: D_z G singular");
  IV cpr = v2(-(DG[1][1] * n0.D[0][2] - DG[0][1] * n0.D[1][2]) / dd, -(-DG[1][0] * n0.D[0][2] + DG[0][0] * n0.D[1][2]) / dd);
  bool incl = absmax(Tef[0]).rightBound() <= rlem.leftBound() && absmax(Tef[1]).rightBound() <= rlem.leftBound();
  std::printf("FP frame radii ru %s rs %s  Y %s %s  lhs %s %s -> %s ; inside the lem ball (uniqueness, lem's H bounds apply): %s\n", e(rfp[0]).c_str(), e(rfp[1]).c_str(),
    e(Yf[0]).c_str(), e(Yf[1]).c_str(), e(lf[0]).c_str(), e(lf[1]).c_str(), fpok ? "CERTIFIED" : "FAIL", incl ? "YES" : "NO");
  std::printf("CPRIME x %s\nCPRIME px %s\n", e(cpr[0]).c_str(), e(cpr[1]).c_str()); std::fflush(stdout);
  if (!fpok || !incl) { std::printf("RESULT bvp5 FAIL (stage 0)\n"); return 3; }
  // ---- stage 1: thin centre passes; F(Xbar) without the node-0 offset; A; radii from the thin estimate
  IV w0 = v2(xb, pb) + T * v2(ub, MpInterval(0)); std::vector<IV> Cpt(m);
  Cpt[0] = IV(3); Cpt[0][0] = w0[0]; Cpt[0][1] = w0[1]; Cpt[0][2] = bm;
  for (int i = 1; i < m; ++i) { Cpt[i] = IV(3); Cpt[i][0] = zb[i][0]; Cpt[i][1] = zb[i][1]; Cpt[i][2] = bm; }
  std::vector<Ret> th(m); for (int i = 0; i < m; ++i) { th[i] = ret1(f, Lf, Cpt[i], ts[i], order, tol); std::printf("THIN node %d P %s %s\n", i, e(th[i].P[0]).c_str(), e(th[i].P[1]).c_str()); std::fflush(stdout); }
  auto buildDF = [&](const std::vector<IM>& D, const MpInterval& hu) { IM DF(N, N);
    IV c0 = Dw(D[0]) * col(T, 0) + (Dw(D[0]) * col(T, 1)) * hu; DF[0][0] = c0[0]; DF[1][0] = c0[1];   // DP T first, then the interval (no box wrapping)
    for (int i = 0; i < m - 1; ++i) { int cl = 1 + 2 * i; DF[2 * i][cl] = -1; DF[2 * i + 1][cl + 1] = -1;
      if (2 * i + 2 < N - 1) { for (int a = 0; a < 2; ++a) for (int b = 0; b < 2; ++b) DF[2 * i + 2 + a][cl + b] = D[i + 1][a][b]; }
      else { DF[N - 1][cl] = D[i + 1][1][0]; DF[N - 1][cl + 1] = D[i + 1][1][1]; } }
    return DF; };
  auto buildFb = [&](const std::vector<IM>& D, const IV& cp, const MpInterval& hb) { IV Fb(N);
    IV b0 = Dw(D[0]) * cp + (Dw(D[0]) * col(T, 1)) * hb + Db(D[0]); Fb[0] = b0[0]; Fb[1] = b0[1];
    for (int i = 1; i < m - 1; ++i) { Fb[2 * i] = D[i][0][2]; Fb[2 * i + 1] = D[i][1][2]; } Fb[N - 1] = D[m - 1][1][2]; return Fb; };
  IV F(N); for (int i = 0; i < m - 1; ++i) { F[2 * i] = th[i].P[0] - zb[i + 1][0]; F[2 * i + 1] = th[i].P[1] - zb[i + 1][1]; } F[N - 1] = th[m - 1].P[1];
  IV Xt(N); Xt[0] = upr; for (int i = 1; i < m; ++i) { Xt[2 * i - 1] = zp[i][0]; Xt[2 * i] = zp[i][1]; }
  std::vector<IM> Dthin(m); for (int i = 0; i < m; ++i) Dthin[i] = th[i].D;
  IM A = approxInv(buildDF(Dthin, MpInterval(0)));
  MpInterval hu0 = Lc * absmax(ub); IV off0 = (Dw(Dthin[0]) * T) * v2(symI(rfp[0]), symI(rfp[1]) + symI(hu0));   // (DP T) e: the stable radius contracts
  IV Fe = F; Fe[0] += off0[0]; Fe[1] += off0[1];
  IV Yest = absV(A * Fe) + absV(A * (buildDF(Dthin, MpInterval(0)) * Xt + buildFb(Dthin, ctv, MpInterval(0)))) * hw;
  IV r(N); for (int i = 0; i < N; ++i) r[i] = MpInterval((Yest[i] * 2 + MpInterval(1e-40)).rightBound());
  std::printf("YEST u %s |AF| %s |A DtauF| hw %s\n", e(Yest[0]).c_str(), e(absV(A * Fe)[0]).c_str(), e(absV(A * (buildDF(Dthin, MpInterval(0)) * Xt + buildFb(Dthin, ctv, MpInterval(0))))[0] * hw).c_str());
  MpInterval reach = absmax(ub) + r[0] + absmax(upr) * hw;
  std::printf("BALL r_u %s (reach |u| <= %s vs deltastar %s) r_max %s\n", e(r[0]).c_str(), e(reach).c_str(), e(dstar).c_str(), e(*std::max_element(r.begin(), r.end(), [](const MpInterval& x, const MpInterval& y) { return x.rightBound() < y.rightBound(); })).c_str());
  std::printf("MARGIN deltastar - reach %s (fraction of deltastar %s)\n", e(dstar - reach).c_str(), e((dstar - reach) / dstar).c_str());
  std::fflush(stdout);
  if (!(reach.rightBound() <= dstar.leftBound())) { std::printf("RESULT bvp5 FAIL (lemma reach: |u| + r exceeds deltastar)\n"); return 3; }
  // ---- stage 2: C^2 node sets over the ball x B
  MpInterval Uu = ub + upr * Bo + symI(r[0]); MpInterval Hh = symI(Lc * absmax(Uu));
  std::vector<Node5> nd(m); bool ppd = S.kv.count("sets") && S.v("sets")[0] == "ppd";
  std::printf("NODE SETS %s\n", ppd ? "parallelepiped (registered)" : "box"); std::fflush(stdout);
  if (!ppd) {
    { IV w = T * v2(symI(rfp[0]) + Uu, symI(rfp[1]) + Hh); IV U(3); U[0] = xb + ctx * Bo + w[0]; U[1] = pb + ctp * Bo + w[1]; U[2] = B;
      nd[0] = node5(f, Lf, Cpt[0], U, ts[0], order, tol, "n0"); }
    for (int i = 1; i < m; ++i) { IV U(3); U[0] = zb[i][0] + zp[i][0] * Bo + symI(r[2 * i - 1]); U[1] = zb[i][1] + zp[i][1] * Bo + symI(r[2 * i]); U[2] = B;
      nd[i] = node5(f, Lf, Cpt[i], U, ts[i], order, tol, "n" + std::to_string(i)); }
  } else {
    // node 0: x = zhat(beta) + T(u-hat(beta) + e_u, e_s + h); beta column = c~ + T(u~', 0); radii = the hull of T(e_u + [-r_0, r_0], e_s + h)
    { IV wr = T * v2(symI(rfp[0]) + symI(r[0]), symI(rfp[1]) + Hh); IM C3(3, 3); C3[0][0] = 1; C3[1][1] = 1; C3[2][2] = 1;
      C3[0][2] = ctx + T[0][0] * upr; C3[1][2] = ctp + T[1][0] * upr; IV r3(3); r3[0] = up(wr[0]); r3[1] = up(wr[1]); r3[2] = hw;
      nd[0] = node5p(f, Lf, Cpt[0], C3, r3, ts[0], order, tol, "n0"); }
    for (int i = 1; i < m; ++i) { IM C3(3, 3); C3[0][0] = 1; C3[1][1] = 1; C3[2][2] = 1; C3[0][2] = zp[i][0]; C3[1][2] = zp[i][1];
      IV r3(3); r3[0] = r[2 * i - 1]; r3[1] = r[2 * i]; r3[2] = hw; nd[i] = node5p(f, Lf, Cpt[i], C3, r3, ts[i], order, tol, "n" + std::to_string(i)); }
  }
  std::vector<IM> Ds(m); for (int i = 0; i < m; ++i) Ds[i] = nd[i].D;
  // h_beta at the start point: [-H_beta, H_beta] intersected with [-H_ubeta |u|, H_ubeta |u|] (h_beta(0, beta) = 0); both valid
  MpInterval hbU = isect(symI(Hb), symI(Hub * absmax(Uu)));
  IV off = (Dw(Ds[0]) * T) * v2(symI(rfp[0]), symI(rfp[1]) + symI(hu0)); IV Fc = F; Fc[0] += off[0]; Fc[1] += off[1];
  IM DF = buildDF(Ds, symI(Lc)); IV Fb = buildFb(Ds, cpr, hbU);
  IV Y = absV(A * Fc) + absV(A * (DF * Xt + Fb)) * hw; IM ID(N, N); for (int i = 0; i < N; ++i) ID[i][i] = 1;
  IM Zm = absM(IM(ID - A * DF)); IV lhs; bool ok = kraw_vec(Y, Zm, r, lhs);
  MpInterval zw(0); for (int i = 0; i < N; ++i) { MpInterval s(0); for (int j = 0; j < N; ++j) s += Zm[i][j] * r[j]; MpInterval q = s / r[i]; if (q.rightBound() > zw.rightBound()) zw = MpInterval(q.rightBound()); }
  std::printf("BVP KRAWCZYK %s ; weighted ||I - A DF|| %s ; Y_u %s r_u %s\n", ok ? "CERTIFIED" : "FAIL", e(zw).c_str(), e(Y[0]).c_str(), e(r[0]).c_str());
  for (int i = 0; i < N; ++i) std::printf("KV %d Y %s lhs %s r %s\n", i, e(Y[i]).c_str(), e(lhs[i]).c_str(), e(r[i]).c_str());
  std::fflush(stdout);
  if (!ok || !(zw.rightBound() < 1)) { std::printf("RESULT bvp5 FAIL (half BVP)\n"); return 3; }
  // ---- X' = -DF^-1 d_beta F over the set: X0' = mid(A (-Fb)), e = rho + M e, |e|_r <= |rho|_r / (1 - ||M||_r)
  IV X0p = A * (-Fb); for (int i = 0; i < N; ++i) X0p[i] = MpInterval(X0p[i].mid().leftBound());
  IV rho = A * (-Fb - DF * X0p); MpInterval rr(0); for (int i = 0; i < N; ++i) { MpInterval q = up(rho[i]) / r[i]; if (q.rightBound() > rr.rightBound()) rr = MpInterval(q.rightBound()); }
  MpInterval kfac = up(rr / (1 - zw)); IV Xp(N); for (int i = 0; i < N; ++i) Xp[i] = X0p[i] + symI(kfac * r[i]);
  std::printf("SPRIME u' %s\n", e(Xp[0]).c_str()); for (int i = 1; i < m; ++i) std::printf("ZPRIME %d %s %s\n", i, e(Xp[2 * i - 1]).c_str(), e(Xp[2 * i]).c_str());
  // ---- v and v' along the chain; t = v_x / v_px; [t'] = (v_x' v_px - v_x v_px') / v_px^2
  MpInterval hu = symI(Lc), up_ = Xp[0];
  // two thin chains (u~ and s~), then the h_u interval, as S2 (no box wrapping of e = T(1, h_u))
  std::vector<IV> xprime(m); xprime[0] = cpr + T * v2(up_, hu * up_ + hbU); for (int i = 1; i < m; ++i) xprime[i] = v2(Xp[2 * i - 1], Xp[2 * i]);
  std::vector<IM> Dp(m); for (int k = 0; k < m; ++k) { Dp[k] = IM(2, 2); for (int a = 0; a < 2; ++a) for (int b = 0; b < 2; ++b) {
    MpInterval s2 = nd[k].box.D2[a][b][2]; for (int c = 0; c < 2; ++c) s2 += nd[k].box.D2[a][b][c] * xprime[k][c]; Dp[k][a][b] = s2; } }
  auto chain = [&](int from, IV y) { for (int j = from; j < m; ++j) y = Dw(Ds[j]) * y; return y; };   // D_{m-1} ... D_from y
  std::vector<IV> rU(m + 1), rS(m + 1); rU[0] = col(T, 0); rS[0] = col(T, 1);
  for (int k = 0; k < m; ++k) { rU[k + 1] = Dw(Ds[k]) * rU[k]; rS[k + 1] = Dw(Ds[k]) * rS[k]; }
  IV v = rU[m] + rS[m] * hu; IV vp(2); vp[0] = MpInterval(0); vp[1] = MpInterval(0);
  for (int k = 0; k < m; ++k) vp += chain(k + 1, Dp[k] * rU[k]) + chain(k + 1, Dp[k] * rS[k]) * hu;
  vp += rS[m] * (symI(Huu) * up_ + symI(Hub));                         // M T(0, h_uu u' + h_ubeta) = (M s~)(h_uu u' + h_ubeta)
  for (int k = 0; k < m; ++k) { IV y = chain(k + 1, Dp[k] * rU[k]) + chain(k + 1, Dp[k] * rS[k]) * hu; std::printf("VTERM %d v'_x %s v'_px %s\n", k, e(y[0]).c_str(), e(y[1]).c_str()); }
  { IV y = rS[m] * (symI(Huu) * up_ + symI(Hub)); std::printf("VTERM lemma v'_x %s v'_px %s\n", e(y[0]).c_str(), e(y[1]).c_str()); }
  // TELESCOPED (Neon / the Bridge): omega(a, b) = a_x b_px - a_px b_x, det D_k = 1 (area preservation of the section map in (x, p_x)), so
  // t' = [omega(v'_0, v_0) + sum_k omega(D'_k v_k, v_{k+1})] / v_px^2 ; no post-multiplied chains. Check: det(D_k) encloses 1 (else a BUG).
  { auto om = [](const IV& a, const IV& b) { return a[0] * b[1] - a[1] * b[0]; };
    bool detok = true; for (int k = 0; k < m; ++k) { IM Dk = Dw(Ds[k]); MpInterval dt = Dk[0][0] * Dk[1][1] - Dk[0][1] * Dk[1][0];
      std::printf("DET %d %s\n", k, e(dt).c_str()); if (!dt.contains(MpInterval(1))) detok = false; }
    MpInterval vpx2 = (rU[m][1] + rS[m][1] * hu) * (rU[m][1] + rS[m][1] * hu), sum(0);
    MpInterval q0 = symI(Huu) * up_ + symI(Hub); MpInterval t0 = q0 * om(col(T, 1), col(T, 0)) / vpx2;   // omega(s~ q, u~ + s~ h_u) = q omega(s~, u~)
    std::printf("TTERM v0 %s\n", e(t0).c_str()); sum += t0;
    for (int k = 0; k < m; ++k) { IV a = Dp[k] * rU[k] + (Dp[k] * rS[k]) * hu, b = rU[k + 1] + rS[k + 1] * hu; MpInterval tk = om(a, b) / vpx2; sum += tk;
      std::printf("TTERM %d %s\n", k, e(tk).c_str()); }
    MpInterval rwt = MpInterval(sum.rightBound() - sum.leftBound()) / absmax(MpInterval(sum.mid().leftBound()));
    std::printf("TPRIME_TEL [t'] %s rel_width %s 0 %s [t'] ; det(D_k) contains 1 at every node: %s\n", e(sum).c_str(), e(rwt).c_str(), sum.contains(MpInterval(0)) ? "IN" : "NOT IN", detok ? "YES" : "NO (BUG: the identity is not applicable)"); }
  capd_proof::require_finite_all(v, "v"); capd_proof::require_finite_all(vp, "v'");
  if (v[1].contains(MpInterval(0))) { std::printf("RESULT bvp5 FAIL (v_px contains 0)\n"); return 3; }
  MpInterval t = v[0] / v[1], tp = (vp[0] * v[1] - v[0] * vp[1]) / (v[1] * v[1]);
  MpInterval relw = MpInterval(tp.rightBound() - tp.leftBound()) / absmax(MpInterval(tp.mid().leftBound()));
  std::printf("V v_x %s v_px %s\nVPRIME v_x' %s v_px' %s\n", e(v[0]).c_str(), e(v[1]).c_str(), e(vp[0]).c_str(), e(vp[1]).c_str());
  std::printf("T t %s\nTPRIME [t'] %s rel_width %s 0 %s [t']\n", e(t).c_str(), e(tp).c_str(), e(relw).c_str(), tp.contains(MpInterval(0)) ? "IN" : "NOT IN");
  std::printf("RESULT bvp5 OK (development; no claims)\n"); return 0;
}
// D5c pilot: the D and D2 enclosure widths over ONE node set, as a box hull (D5) and as the registered parallelepiped.
static int run_d2cmp(int argc, char** argv) {
  if (argc < 13) { std::cerr << "usage: r1_dev d2cmp Tstop zx zp zpx zpp rx rp b0 b1 order tol\n"; return 2; }
  MpInterval Ts = Qd(argv[2]), zx = Qd(argv[3]), zp = Qd(argv[4]), zpx = Qd(argv[5]), zpp = Qd(argv[6]), rx = Qd(argv[7]), rp = Qd(argv[8]);
  MpInterval B(Qd(argv[9]).leftBound(), Qd(argv[10]).rightBound()), bm(B.mid().leftBound()), hw = absmax(B - bm); int order = std::stoi(argv[11]); double tol = std::stod(argv[12]);
  capd::MpIMap f(mn_vf5, 5, 5, 5); setpar(f); capd::MpIMap L(lift5, 3, 5, 5, 2); setpar(L);
  IV um(3); um[0] = zx; um[1] = zp; um[2] = bm; IM C3(3, 3); C3[0][0] = 1; C3[1][1] = 1; C3[2][2] = 1; C3[0][2] = zpx; C3[1][2] = zpp;
  IV r3(3); r3[0] = rx; r3[1] = rp; r3[2] = hw;
  IV Ub(3); Ub[0] = zx + zpx * (B - bm) + MpInterval(-rx.rightBound(), rx.rightBound()); Ub[1] = zp + zpp * (B - bm) + MpInterval(-rp.rightBound(), rp.rightBound()); Ub[2] = B;
  Ret2 qb = ret2(f, L, Ub, Ts, order, tol); std::printf("BOX done\n"); std::fflush(stdout);
  IV Uh; Ret2 qp = ret2p(f, L, um, C3, r3, Ts, order, tol, Uh);
  auto rel = [](const MpInterval& x) { MpInterval w(x.rightBound() - x.leftBound()); return MpInterval((w / absmax(MpInterval(x.mid().leftBound()))).rightBound()); };
  std::printf("SET box x %s px %s ; ppd hull x %s px %s\n", wd(Ub[0]).c_str(), wd(Ub[1]).c_str(), wd(Uh[0]).c_str(), wd(Uh[1]).c_str());
  MpInterval rmax_b(0), rmax_p(0), lsum(0); int n = 0;
  for (int a = 0; a < 2; ++a) for (int b = 0; b < 3; ++b) std::printf("D %d %d box %s ppd %s (rel %s %s)\n", a, b, wd(qb.D[a][b]).c_str(), wd(qp.D[a][b]).c_str(), e(rel(qb.D[a][b])).c_str(), e(rel(qp.D[a][b])).c_str());
  for (int a = 0; a < 2; ++a) for (int b = 0; b < 3; ++b) for (int c = b; c < 3; ++c) {
    MpInterval rb = rel(qb.D2[a][b][c]), rp2 = rel(qp.D2[a][b][c]);
    std::printf("D2 %d %d %d box %s ppd %s rel %s %s ratio %s\n", a, b, c, wd(qb.D2[a][b][c]).c_str(), wd(qp.D2[a][b][c]).c_str(), e(rb).c_str(), e(rp2).c_str(), e(rp2 / rb).c_str());
    if (rb.rightBound() > rmax_b.rightBound()) rmax_b = rb; if (rp2.rightBound() > rmax_p.rightBound()) rmax_p = rp2; }
  std::printf("D2 max rel box %s ppd %s ratio %s\n", e(rmax_b).c_str(), e(rmax_p).c_str(), e(rmax_p / rmax_b).c_str());
  return 0;
}
// D5c-C3 pilot: the C3 mean-value form of D2 over the registered parallelepiped at one node, against the plain C2/C3 enclosures.
static int run_c3cmp(int argc, char** argv) {
  if (argc < 13) { std::cerr << "usage: r1_dev c3cmp Tstop zx zp zpx zpp rx rp b0 b1 order tol\n"; return 2; }
  MpInterval Ts = Qd(argv[2]), zx = Qd(argv[3]), zp = Qd(argv[4]), zpx = Qd(argv[5]), zpp = Qd(argv[6]), rx = Qd(argv[7]), rp = Qd(argv[8]);
  MpInterval B(Qd(argv[9]).leftBound(), Qd(argv[10]).rightBound()), bm(B.mid().leftBound()), hw = absmax(B - bm); int order = std::stoi(argv[11]); double tol = std::stod(argv[12]);
  capd::MpIMap f(mn_vf5, 5, 5, 5); setpar(f); capd::MpIMap L(lift5, 3, 5, 5, 2); setpar(L);
  IV um(3); um[0] = zx; um[1] = zp; um[2] = bm; IM C3(3, 3); C3[0][0] = 1; C3[1][1] = 1; C3[2][2] = 1; C3[0][2] = zpx; C3[1][2] = zpp;
  IV r3(3); r3[0] = rx; r3[1] = rp; r3[2] = hw; IV rt(3); for (int i = 0; i < 3; ++i) rt[i] = MpInterval(-r3[i].rightBound(), r3[i].rightBound());
  Ret2 c0 = ret2(f, L, um, Ts, order, tol); std::printf("THIN C2 at the centre done\n"); std::fflush(stdout);   // thin C2 at the centre
  Ret3 q = ret3p(order, tol, um, C3, r3, Ts);
  auto rel = [](const MpInterval& x) { MpInterval w(x.rightBound() - x.leftBound()); return MpInterval((w / absmax(MpInterval(x.mid().leftBound()))).rightBound()); };
  MpInterval mxp(0), mxm(0), mxi(0);
  for (int a = 0; a < 2; ++a) for (int b = 0; b < 3; ++b) for (int cc = b; cc < 3; ++cc) {
    MpInterval mv = c0.D2[a][b][cc];   // D2(u) = D2(um) + sum_f (sum_e D3[.][e] C3[e][f]) rt_f  (the segment um -> u lies in the convex set)
    for (int fcol = 0; fcol < 3; ++fcol) { MpInterval g(0); for (int ee = 0; ee < 3; ++ee) g += q.D3[a][b][cc][ee] * C3[ee][fcol]; mv += g * rt[fcol]; }
    MpInterval used = isect(q.D2[a][b][cc], mv);
    std::printf("D2 %d %d %d plainC3 rel %s mv rel %s used rel %s (thin centre rel %s) D3 %s\n", a, b, cc, e(rel(q.D2[a][b][cc])).c_str(), e(rel(mv)).c_str(), e(rel(used)).c_str(), e(rel(c0.D2[a][b][cc])).c_str(), e(q.D3[a][b][cc][0]).c_str());
    if (rel(q.D2[a][b][cc]).rightBound() > mxp.rightBound()) mxp = rel(q.D2[a][b][cc]); if (rel(mv).rightBound() > mxm.rightBound()) mxm = rel(mv); if (rel(used).rightBound() > mxi.rightBound()) mxi = rel(used); }
  std::printf("D2 max rel: plain(C3 pass) %s ; mean-value %s ; intersection %s\n", e(mxp).c_str(), e(mxm).c_str(), e(mxi).c_str());
  return 0;
}
int main(int argc, char** argv) {
  try {
    R::setDefaultPrecision(128);
    if (argc > 1 && std::string(argv[1]) == "fpw") return run_fpw(argc, argv);
    if (argc > 1 && std::string(argv[1]) == "lem") return run_lem(argc, argv);
    if (argc > 1 && std::string(argv[1]) == "bvp") return run_bvp5(argc, argv);
    if (argc > 1 && std::string(argv[1]) == "d2cmp") return run_d2cmp(argc, argv);
    if (argc > 1 && std::string(argv[1]) == "c3cmp") return run_c3cmp(argc, argv);
    if (argc > 1 && std::string(argv[1]) == "ret") return run_ret(argc, argv);
    if (argc < 8) { std::cerr << "usage: r1_dev jet T x y px py beta (exact rationals)\n"; return 2; }
    capd::MpIMap f(mn_vf5, 5, 5, 5); setpar(f);
    IV x0(5); for (int i = 0; i < 5; ++i) x0[i] = Qs(argv[3 + i]);
    capd::MpIC2OdeSolver solver(f, 20); solver.setAbsoluteTolerance(1e-24); solver.setRelativeTolerance(1e-24);   // step control only (double, as in S2)
    capd::MpIC2TimeMap tm(solver);
    capd::MpC2Rect2Set s(x0);
    MpInterval T = Qs(argv[2]);
    IV v = tm(T, s);
    IM D = (IM)s;
    capd_proof::require_finite_all(v, "value"); capd_proof::require_finite_all(D, "D");
    for (int i = 0; i < 5; ++i) std::printf("VAL %d %s\n", i, e(v[i]).c_str());
    for (int i = 0; i < 5; ++i) std::printf("DBETA %d %s\n", i, e(D[i][4]).c_str());
    for (int i = 0; i < 4; ++i) std::printf("DX %d %s\n", i, e(D[i][0]).c_str());
    for (int i = 0; i < 4; ++i) std::printf("H_x_beta %d %s\n", i, e(s(i, 0, 4)).c_str());
    for (int i = 0; i < 4; ++i) std::printf("H_x_x %d %s\n", i, e(s(i, 0, 0)).c_str());
    for (int i = 0; i < 4; ++i) std::printf("H_beta_beta %d %s\n", i, e(s(i, 4, 4)).c_str());
    return 0;
  } catch (std::exception& ex) { std::printf("FAIL %s\n", ex.what()); return 1; }
}
