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
// Usage: r1_dev jet T x y px py beta  |  r1_dev ret Tstop x px beta order tol  |  r1_dev fpw Tstop xbar pxbar b0 b1 r order tol
#include "capd/capdlib.h"
#include "capd/mpcapdlib.h"
#include <gmp.h>
#include <cstdio>
#include <iostream>
#include <string>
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
  Ret a = ret1(f, L, Upt, Tstop, order, tol); Ret2 q = ret2(f, L, U, Tstop, order, tol); IV Dl = U - Upt;
  IM D(2, 3);   // A3(b): the intersection of the plain C2-pass enclosure and the mean-value form
  for (int i = 0; i < 2; ++i) for (int j = 0; j < 3; ++j) {
    MpInterval mv = a.D[i][j]; for (int c = 0; c < 3; ++c) mv += q.D2[i][j][c] * Dl[c];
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
  IM Fz = Ti * Dw * T; IV Fb(2);
  { IV v(2); for (int i = 0; i < 2; ++i) v[i] = D[i][2] + (Dw[i][0] - (i == 0 ? MpInterval(1) : MpInterval(0))) * cp[0] + (Dw[i][1] - (i == 1 ? MpInterval(1) : MpInterval(0))) * cp[1]; Fb = Ti * v; }
  MpInterval Fzz[2][2][2], Fzb[2][2];
  for (int i = 0; i < 2; ++i) for (int j = 0; j < 2; ++j) {
    MpInterval sb(0); for (int al = 0; al < 2; ++al) for (int b = 0; b < 2; ++b) { MpInterval t = q.D2[al][b][2]; for (int c = 0; c < 2; ++c) t += q.D2[al][b][c] * cp[c]; sb += Ti[i][al] * t * T[b][j]; }
    Fzb[i][j] = sb;
    for (int k = 0; k < 2; ++k) { MpInterval s2(0); for (int al = 0; al < 2; ++al) for (int b = 0; b < 2; ++b) for (int c = 0; c < 2; ++c) s2 += Ti[i][al] * q.D2[al][b][c] * T[b][j] * T[c][k]; Fzz[i][j][k] = s2; } }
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
int main(int argc, char** argv) {
  try {
    R::setDefaultPrecision(128);
    if (argc > 1 && std::string(argv[1]) == "fpw") return run_fpw(argc, argv);
    if (argc > 1 && std::string(argv[1]) == "lem") return run_lem(argc, argv);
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
