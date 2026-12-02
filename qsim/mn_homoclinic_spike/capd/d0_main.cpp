// Route 3, step D0 (ROUTE3_D0_PREREG.md, 6e799f8): the Taylor-model remainder R(q, w) of one return map composed with a
// beta-dependent centre, and the jet cost per order. MEASUREMENT code (no claims). Claude Opus 5.5 (Quantum), 2026-12-01.
// MPFR intervals only, under proof_guard.h (guard_build.sh), CAPD C^n jets with beta as the 5th state variable.
//
//   Phi(u) = P(L(u)), u = (a, b, beta): the return map from the 3-D reduced coordinates, through the lift L (5 -> 5, padded:
//   inputs 3 and 4 unused) and CAPD's C^n Poincare map. Its jet is substitutionPowerSeries(JP, JL): JP = the Poincare
//   map's jet over the lifted set (w.r.t. the initial 5-D state), JL = the lift's jet over the u-set. For a THIN centre
//   this gives the Taylor coefficients c_alpha; over the SET S it encloses them for every point of S (Faa di Bruno is
//   pointwise; interval evaluation encloses).
//   Composite in s in [-1, 1]: beta = bbar + (w/2) s, centre ubar(s) = u0 + y(s), y(s) = sum_{k>=1} a_k (w/2)^k s^k (a, b)
//   and (w/2) s (beta). Phi(u0 + y(s) + ball) = T_q(s) + R:
//     T_q   = the s-degree <= q part of sum_{|alpha|<=q} c_alpha y(s)^alpha (thin order-q jet);
//     part1 = the s-degree > q part of that sum, bounded on [-1, 1] (sum of |coefficients|);
//     part2 = sum_{|alpha| = q+1} |c_alpha|_S |y|^alpha, |c_alpha|_S from the SET jet of order q+1 (Lagrange remainder on
//             the segment u0 -> u0 + y(s), which lies in S because S is convex and covers u0 + y(s));
//     ball  = sum_j |dPhi/du_j|_S r_j (reported separately: it enters the Krawczyk's Z, not Y).
//   Coverage (gate): S = um + C3 [-r3, r3] must contain u0 + y(s) +- ball for all s (checked with s subdivided, outward).
// Modes: d0_main {mn|kepler} SPEC   (kepler = control K1, closed-form beta-dependence; the same code path)
//        d0_main coverplant SPEC   (control K2: the set's beta radius shrunk to 1/8 must be REFUSED by coverage)
//        d0_main covercheck SPEC   (the coverage gate alone: K5 a linear centre must be ACCEPTED; K6 a planted nonlinear term must be REFUSED)
//        d0_main nanplant SPEC     (control K3p: a NaN planted in the Poincare jet must be REFUSED by the finiteness rule)
//        d0_main k4 SPEC           (control K4: the order-2/3 thin and set derivatives of Phi, printed for comparison with r1_dev)
//        d0_main diag SPEC         (amendment A2, DIAGNOSTIC ONLY: one set pass at order nset[0] with per-step width prints
//                                   (WID lines) along the return; no R and no cost reading is taken from it)
//        d0_main diag0 SPEC        (D1, DIAGNOSTIC ONLY: the same start set moved as a C0-only Lohner set, MpC0Rect2Set with
//                                   the C1 Taylor solver; WID lines with aff from mid(C) and CAPD's own remainder B r)
//   D1 spec keys (diagnostic only): 'diagT T' stops the time map at T (no Poincare step; RESULT ... TIMEMAP_DONE);
//   'zeroseed 1' drops the lift remainder from the start set (NON-RIGOROUS: the set no longer encloses the lifted set).
//   D3 check 3 key (diag0 only): 'set0 rect2|norg|pped2|trip' picks the C0 set: MpC0Rect2Set (default), MpC0Rect2Set with
//   setFactor(1e300) (reorganisation never fires: no reorganisation), MpC0Pped2Set, MpC0TripletonSet. A SET0 line names it.
// Option 1 (amendment O1) keys: 'setcn rect2|pped2' picks the C^n set (MpCnRect2Set, or MpCnPped2Set = CnRect2Set with the
//   inverse-QR policy of MpC0Pped2Set); 'dread 1' adds the D / D' Taylor-model readings (REMD, REMDP, BALLD lines, and
//   K1D lines on Kepler). Mode 'v8' (K-v8): from a thin order-2 jet, v_8 = D_8^-1 v_9 and D'_8 v_8 against D5d's VTERM 8
//   (spec keys xprime, v9 = mid width pairs, vt8 = mid width pairs).
// Checkpoints (amendment A2): every pass's jet is written exactly (MPFR %Ra hex bounds) to <dump>_<thin|set><n>.jet when the
// spec has 'dump PREFIX'; 'load thin<n> FILE set<n> FILE ...' reads a pass back instead of computing it (LOADED line).
// No watchdog, no caps (no-hard-caps rule).
#include "capd/capdlib.h"
#include "capd/mpcapdlib.h"
#include <gmp.h>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
// option 1 (ROUTE3_D0_PREREG.md, amendment O1): the C^n doubleton with the inverse-QR (parallelepiped) policy and factor
// reorganisation, i.e. the same policy as MpC0Pped2Set (D3 check 3), in CAPD's C^n set. Declared BEFORE proof_guard.h,
// which poisons the bare template names; its scalar is MPFR (capd::MpIMatrix), and check_proof_object.sh still checks
// the object for any double scalar.
#include "capd/dynset/CnRect2Set.hpp"                                    // the template bodies: the library ships only its own policy instances
typedef capd::dynset::CnRect2Set<capd::MpIMatrix, capd::dynset::FactorReorganization<capd::dynset::InverseQRPolicy<>>> MpCnPped2Set;
#include "proof_guard.h"
using capd::MpInterval; using capd::autodiff::Node; typedef capd::MpFloat R; typedef capd::MpIVector IV; typedef capd::MpIMatrix IM;
typedef capd::MpIMap::JetType JetT;
struct RepAccess : capd::multiPrec::MpReal { static constexpr auto rep = &RepAccess::mpfr_rep; };
static MpInterval Q(const std::string& s0) {          // decimal or rational string -> exact rational, outward-rounded
  std::string s = s0; bool neg = false;
  if (!s.empty() && (s[0] == '-' || s[0] == '+')) { neg = s[0] == '-'; s = s.substr(1); }
  size_t e = s.find_first_of("eE"); long ex = 0;
  if (e != std::string::npos) { ex = std::stol(s.substr(e + 1)); s = s.substr(0, e); }
  size_t dot = s.find('.'); std::string num, den = "1";
  if (s.find('/') != std::string::npos) { num = s; den = ""; }
  else if (dot != std::string::npos) { num = s.substr(0, dot) + s.substr(dot + 1); den = "1" + std::string(s.size() - dot - 1, '0'); }
  else num = s;
  if (ex > 0 && den != "") num += std::string(ex, '0'); else if (ex < 0 && den != "") den += std::string(-ex, '0');
  std::string qs = den == "" ? num : num + "/" + den; if (neg) qs = "-" + qs;
  mpq_t q; mpq_init(q); if (mpq_set_str(q, qs.c_str(), 10) != 0) throw std::runtime_error("bad rational: " + s0); mpq_canonicalize(q);
  R lo, hi; mpfr_set_q(lo.*RepAccess::rep, q, MPFR_RNDD); mpfr_set_q(hi.*RepAccess::rep, q, MPFR_RNDU); mpq_clear(q); return MpInterval(lo, hi);
}
static std::string ee(const MpInterval& x) { R m = x.mid().leftBound(); char* s = nullptr; mpfr_asprintf(&s, "%.20Re", m.*RepAccess::rep); std::string o(s); mpfr_free_str(s);
  R w = x.rightBound() - x.leftBound(); char* t = nullptr; mpfr_asprintf(&t, "%.2Re", w.*RepAccess::rep); o += " w " + std::string(t); mpfr_free_str(t); return o; }
static std::string up(const MpInterval& x) { char* s = nullptr; R h = x.rightBound(); mpfr_asprintf(&s, "%.4RUe", h.*RepAccess::rep); std::string o(s); mpfr_free_str(s); return o; }
static MpInterval mag(const MpInterval& a) { R l = a.leftBound(), h = a.rightBound(); if (l < 0) l = -l; if (h < 0) h = -h; return MpInterval(l > h ? l : h); }
static MpInterval sym(const MpInterval& r) { return MpInterval(-r.rightBound(), r.rightBound()); }
static double dU(const R& x) { return mpfr_get_d(x.*RepAccess::rep, MPFR_RNDU); }
static double wid(const MpInterval& x) { R w = x.rightBound() - x.leftBound(); return dU(w); }
static double amag(const MpInterval& x) { return dU(mag(x).rightBound()); }
static std::string hexR(const R& x) { char* s = nullptr; mpfr_asprintf(&s, "%Ra", x.*RepAccess::rep); std::string o(s); mpfr_free_str(s); return o; }
static R fromHex(const std::string& t) { R x; if (mpfr_set_str(x.*RepAccess::rep, t.c_str(), 0, MPFR_RNDN) != 0) throw std::runtime_error("bad hex in jet file: " + t); return x; }

struct Spec { std::map<std::string, std::vector<std::string>> kv;
  Spec(const char* fn) { std::ifstream in(fn); if (!in) throw std::runtime_error("cannot open spec"); std::string ln;
    while (std::getline(in, ln)) { std::istringstream is(ln); std::string k, v; if (!(is >> k) || k[0] == '#') continue; while (is >> v) kv[k].push_back(v); } }
  const std::vector<std::string>& v(const std::string& k) const { auto it = kv.find(k); if (it == kv.end()) throw std::runtime_error("spec key missing: " + k); return it->second; }
  MpInterval q(const std::string& k, size_t i = 0) const { return Q(v(k).at(i)); }
  int i(const std::string& k) const { return std::stoi(v(k).at(0)); }
  double d(const std::string& k) const { return std::stod(v(k).at(0)); }
};

// ---------------- fields (state x, y, px, py, beta for MN; x, y, vx, vy, beta for Kepler) and lifts (5 -> 5, padded)
inline Node mn_exp(const Node& a) { return capd_proof::node_exp(a); }
inline MpInterval mn_exp(const MpInterval& a) { return exp(a); }
#include "gen/mn_field.h"
void mn_vf5(Node, Node in[], int, Node o[], int, Node par[], int) {
  Node c[5] = {par[0], par[1], in[4], par[2], par[3]}; mn_field<Node>(in, o, c); o[4] = par[4];
}
void mn_lift5(Node, Node in[], int, Node o[], int, Node par[], int) {   // (x, px, beta, -, -) -> (x, 0, px, p_y, beta)
  Node c[5] = {par[0], par[1], in[2], par[2], par[3]}; Node xy[2] = {in[0], par[4]}, g[3]; mn_lift<Node>(xy, g, c);
  o[0] = in[0]; o[1] = par[4]; o[2] = in[1]; o[3] = sqrt((-1 - g[0] * in[1] * in[1] - 2 * g[2]) / g[1]); o[4] = in[2];
}
static void mn_setpar(capd::MpIMap& f) {
  f.setParameter(0, Q("4")); f.setParameter(1, Q("-1/3")); f.setParameter(2, Q("0.93528150456799871854"));
  f.setParameter(3, Q("12.972532035607280691")); f.setParameter(4, MpInterval(0));
}
void kep_vf5(Node, Node in[], int, Node o[], int, Node par[], int) {    // planar Kepler, mu = 1 + beta
  Node r2 = in[0] * in[0] + in[1] * in[1]; Node r3 = r2 * sqrt(r2); Node mu = par[0] + in[4];
  o[0] = in[2]; o[1] = in[3]; o[2] = -mu * in[0] / r3; o[3] = -mu * in[1] / r3; o[4] = par[1];
}
void kep_lift5(Node, Node in[], int, Node o[], int, Node par[], int) {  // (x0, vy0, beta, -, -) -> (x0, 0, 0, vy0, beta)
  o[0] = in[0]; o[1] = par[1]; o[2] = par[1]; o[3] = in[1]; o[4] = in[2];
}
static void kep_setpar(capd::MpIMap& f) { f.setParameter(0, MpInterval(1)); f.setParameter(1, MpInterval(0)); }

struct Problem { bool kepler; int secCoord; capd::poincare::CrossingDirection dir; int rows[2]; MpInterval Tstop; int torder; double tol; };

static std::vector<int> mpix(const capd::vectalg::Multipointer& m) { return std::vector<int>(m.begin(), m.end()); }

// amendment A2 (diagnostic): per-step widths of the moving C^n set. hull = C0 hull width (x, y, px, py); aff = width of the
// affine image of the initial parallelepiped, sum_j |mid(D) B5|_ij 2 r0_j (D = the set's first-order jet, mid); exc = hull - aff
// (the non-affine part: C0 remainder plus wrapping; CAPD's own r, B are private, so this is the accessible measure);
// J<k> = max width over the order-k jet coefficients (rows 0..3), with that order's max |mid| (mag).
static bool g_diag = false, g_diag0 = false, g_zeroseed = false; static std::string g_set0 = "rect2"; static std::string g_setcn = "rect2"; static bool g_hasT = false; static MpInterval g_diagT(0);
template <class SetT> static void widprint(const char* tag, long step, const MpInterval& t, double h, const SetT& s, const IM& B5, const IV& r0, int n) {
  IV v = (IV)s; IM D = (IM)s; std::printf("WID %s step %ld t %.6f h %.3e hull", tag, step, dU(t.rightBound()), h);
  double hull[4], aff[4];
  for (int i = 0; i < 4; ++i) { hull[i] = wid(v[i]); std::printf(" %.3e", hull[i]); }
  std::printf(" aff");
  for (int i = 0; i < 4; ++i) { double a = 0; for (int j = 0; j < 5; ++j) { MpInterval c(0); for (int k = 0; k < 5; ++k) c += MpInterval(D[i][k].mid().leftBound()) * B5[k][j]; a += amag(c) * 2 * dU(r0[j].rightBound()); } aff[i] = a; std::printf(" %.3e", a); }
  std::printf(" exc"); for (int i = 0; i < 4; ++i) std::printf(" %.3e", hull[i] - aff[i]);
  const auto& J = s.currentSet();
  for (int k = 1; k <= n; ++k) { double mw = 0, mm = 0; capd::vectalg::Multipointer m = J.first(k);
    do { for (int i = 0; i < 4; ++i) { mw = std::max(mw, wid(J(m)[i])); mm = std::max(mm, amag(J(m)[i])); } } while (J.hasNext(m));
    std::printf(" J%d w %.3e mag %.3e", k, mw, mm); }
  std::printf("\n"); std::fflush(stdout);
}
// D1: the C0-only set's line. aff = sum_j |mid(C)_ij| 2 r0_j (C = CAPD's matrix on r0; at the start C = B5, so the start
// line equals the C^n run's); exc = hull - aff; Cw = max width of C over rows 0..3; Br = per-component width of B r.
template <class SetT> static IV brOf(const SetT& s) { return s.get_B() * s.get_r(); }
static IV brOf(const capd::MpC0TripletonSet& s) { IV z(4); for (int i = 0; i < 4; ++i) z[i] = MpInterval(0); (void)s; return z; }   // D3: Br not printed for the tripleton (prints 0)
template <class SetT> static void widprint0(const char* tag, long step, const MpInterval& t, double h, const SetT& s, int n) {
  IV v = (IV)s; IM C = s.get_C(); IV r0 = s.get_r0(); IV Br = brOf(s);
  std::printf("WID %s step %ld t %.6f h %.3e hull", tag, step, dU(t.rightBound()), h); double hull[4], aff[4];
  for (int i = 0; i < 4; ++i) { hull[i] = wid(v[i]); std::printf(" %.3e", hull[i]); }
  std::printf(" aff"); for (int i = 0; i < 4; ++i) { double a = 0; for (int j = 0; j < n; ++j) a += amag(MpInterval(C[i][j].mid().leftBound())) * 2 * dU(r0[j].rightBound()); aff[i] = a; std::printf(" %.3e", a); }
  std::printf(" exc"); for (int i = 0; i < 4; ++i) std::printf(" %.3e", hull[i] - aff[i]);
  double cw = 0; for (int i = 0; i < 4; ++i) for (int j = 0; j < n; ++j) cw = std::max(cw, wid(C[i][j]));
  std::printf(" Cw %.3e Br", cw); for (int i = 0; i < 4; ++i) std::printf(" %.3e", wid(Br[i]));
  std::printf("\n"); std::fflush(stdout);
}
static void diagDone(long st, std::chrono::steady_clock::time_point t0) {   // D1: the registered stop, no Poincare step
  std::printf("WIDEND timemap steps %ld\nWIDWALL %.1f s\nRESULT d0 diag TIMEMAP_DONE (stopped at diagT; diagnostic only: no reading)\n", st,
              std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count());
  std::fflush(stdout); std::exit(0);
}
// checkpoint: exact dump / load of a jet (all coefficients, value part included)
static void dumpJet(const JetT& J, const std::string& fn) {
  FILE* f = std::fopen(fn.c_str(), "w"); if (!f) throw std::runtime_error("cannot write " + fn);
  std::fprintf(f, "JET dim %d degree %d\n", (int)J.dimension(), (int)J.degree());
  for (int i = 0; i < (int)J.dimension(); ++i) std::fprintf(f, "C 0 - %d %s %s\n", i, hexR(J()[i].leftBound()).c_str(), hexR(J()[i].rightBound()).c_str());
  for (int k = 1; k <= (int)J.degree(); ++k) { capd::vectalg::Multipointer m = J.first(k);
    do { std::string t; for (int x : mpix(m)) t += std::to_string(x);
      for (int i = 0; i < (int)J.dimension(); ++i) std::fprintf(f, "C %d %s %d %s %s\n", k, t.c_str(), i, hexR(J(m)[i].leftBound()).c_str(), hexR(J(m)[i].rightBound()).c_str()); } while (J.hasNext(m)); }
  std::fprintf(f, "END\n"); std::fclose(f);
}
static JetT loadJet(const std::string& fn, int n) {
  std::ifstream in(fn); if (!in) throw std::runtime_error("cannot open " + fn); std::string w; int dim, deg; in >> w >> w >> dim >> w >> deg;
  if (dim != 5 || deg != n) throw std::runtime_error("jet file shape mismatch: " + fn);
  JetT J(5, 5, n); long cnt = 0, want = 5;
  for (int k = 1; k <= n; ++k) { capd::vectalg::Multipointer m = J.first(k); do { want += 5; } while (J.hasNext(m)); }
  while (in >> w && w == "C") { int k, i; std::string t, lo, hi; in >> k >> t >> i >> lo >> hi; MpInterval v(fromHex(lo), fromHex(hi));
    if (k == 0) J()[i] = v; else { capd::vectalg::Multipointer m = J.first(k); bool found = false;
      do { std::string u; for (int x : mpix(m)) u += std::to_string(x); if (u == t) { J(m)[i] = v; found = true; break; } } while (J.hasNext(m));
      if (!found) throw std::runtime_error("jet file index not found: " + t); }
    ++cnt; }
  if (w != "END" || cnt != want) throw std::runtime_error("jet file incomplete: " + fn);
  return J;
}

// the jet of Phi = P o L over the parallelepiped S = {um + C3 t : |t_i| <= r3_i} (thin when r3 = 0), degree n
static JetT phiJet(const Problem& pb, int n, const IV& um, const IM& C3, const IV& r3, bool plantNaN, double& secs) {
  auto t0 = std::chrono::steady_clock::now();
  capd::MpIMap f(pb.kepler ? kep_vf5 : mn_vf5, 5, 5, pb.kepler ? 2 : 5, n), L(pb.kepler ? kep_lift5 : mn_lift5, 5, 5, pb.kepler ? 2 : 5, n);
  if (pb.kepler) { kep_setpar(f); kep_setpar(L); } else { mn_setpar(f); mn_setpar(L); }
  IV rt(3); for (int i = 0; i < 3; ++i) rt[i] = sym(r3[i]);
  IV U3 = um + C3 * rt; IV U(5), um5(5); for (int i = 0; i < 3; ++i) { U[i] = U3[i]; um5[i] = um[i]; } U[3] = U[4] = um5[3] = um5[4] = MpInterval(0);
  IM DLm(5, 5); IV xm = L(um5, DLm); IM DLU(5, 5); L(U, DLU);
  JetT JL(5, 5, n); L(U, JL);                                               // the lift's jet over the u-set
  IM C5(5, 5); for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) C5[i][j] = C3[i][j];
  IM Bm = DLm * C5; IM B5(5, 5); for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) B5[i][j] = MpInterval(Bm[i][j].mid().leftBound());
  IV c(5); for (int i = 0; i < 5; ++i) c[i] = MpInterval(xm[i].mid().leftBound());
  IV r0(5); for (int i = 0; i < 3; ++i) r0[i] = rt[i]; r0[3] = r0[4] = MpInterval(0);
  IV rem = (xm - c) + (DLU * C5 - B5) * r0;                                // L(um + C3 t) - c - B t, for every t (mean value)
  capd_proof::require_finite_all(rem, "lifted set remainder");
  if (g_zeroseed) { for (int i = 0; i < 5; ++i) rem[i] = MpInterval(0); std::printf("ZEROSEED NON-RIGOROUS DIAGNOSTIC: the lift remainder is dropped\n"); }
  if (g_diag0) {                                                            // D1 (i): the SAME start set as a C0-only Lohner set
    capd::MpIMap f0(mn_vf5, 5, 5, 5, 1); mn_setpar(f0); capd::MpIOdeSolver s0(f0, pb.torder); s0.setAbsoluteTolerance(pb.tol); s0.setRelativeTolerance(pb.tol);
    capd::MpITimeMap tm0(s0); MpInterval T0 = g_hasT ? g_diagT : pb.Tstop; long st = 0;
    auto run0 = [&](auto& z) { widprint0("start", 0, MpInterval(0), 0.0, z, 5); tm0.stopAfterStep(true); double tp = 0;
      do { tm0(T0, z); ++st; double tc = dU(tm0.getCurrentTime().rightBound()); widprint0("step", st, tm0.getCurrentTime(), tc - tp, z, 5); tp = tc; } while (!tm0.completed()); };
    std::printf("SET0 %s\n", g_set0.c_str()); std::fflush(stdout);
    if (g_set0 == "rect2") { capd::MpC0Rect2Set z(c, B5, r0, rem); run0(z); }
    else if (g_set0 == "norg") { capd::MpC0Rect2Set z(c, B5, r0, rem); z.setFactor(1e300); run0(z); }
    else if (g_set0 == "pped2") { capd::MpC0Pped2Set z(c, B5, r0, rem); run0(z); }
    else if (g_set0 == "trip") { capd::MpC0TripletonSet z(c, B5, r0, rem); run0(z); }
    else throw std::runtime_error("set0 must be rect2|norg|pped2|trip");
    if (g_hasT) diagDone(st, t0);
    throw std::runtime_error("diag0 needs diagT");
  }
  capd::MpICnOdeSolver solver(f, pb.torder); solver.setAbsoluteTolerance(pb.tol); solver.setRelativeTolerance(pb.tol);
  capd::MpICnTimeMap tm(solver); MpInterval T = (g_diag && g_hasT) ? g_diagT : pb.Tstop;
  std::printf("SETCN %s\n", g_setcn.c_str()); std::fflush(stdout);
  auto cnpass = [&](auto& s) -> JetT {                                       // option 1: the same pass for either C^n set type
  if (g_diag) {                                                              // A2: dense output, the SAME steps as tm(T, s)
    widprint("start", 0, MpInterval(0), 0.0, s, B5, r0, n); tm.stopAfterStep(true); long st = 0; double tp = 0;
    do { tm(T, s); ++st; double tc = dU(tm.getCurrentTime().rightBound()); widprint("step", st, tm.getCurrentTime(), tc - tp, s, B5, r0, n); tp = tc; } while (!tm.completed());
    if (g_hasT) diagDone(st, t0);
    tm.stopAfterStep(false); std::printf("WIDEND timemap steps %ld\n", st); std::fflush(stdout);
  } else tm(T, s);
  IV cS = (IV)s; MpInterval sc = cS[pb.secCoord];                         // must be strictly on the approach side at Tstop
  bool ok = pb.dir == capd::poincare::MinusPlus ? sc.rightBound() < 0 : sc.leftBound() > 0;
  if (!ok) throw std::runtime_error("section coordinate at Tstop not certified on the approach side");
  capd::MpICoordinateSection section(5, pb.secCoord); capd::MpICnPoincareMap pm(solver, section, pb.dir);
  JetT phi(5, n); MpInterval rtt; IV P = pm(s, phi, rtt); JetT JP = pm.computeDP(phi);
  if (g_diag) { std::printf("WIDPOINCARE return time w %.3e P w", wid(rtt)); for (int i = 0; i < 4; ++i) std::printf(" %.3e", wid(P[i]));
    for (int k = 1; k <= n; ++k) { double mw = 0, mm = 0; capd::vectalg::Multipointer m = JP.first(k);
      do { for (int i = 0; i < 4; ++i) { mw = std::max(mw, wid(JP(m)[i])); mm = std::max(mm, amag(JP(m)[i])); } } while (JP.hasNext(m));
      std::printf(" JP%d w %.3e mag %.3e", k, mw, mm); } std::printf("\n"); std::fflush(stdout); }
  if (plantNaN) { capd::vectalg::Multipointer m1 = JP.first(1); R nan; mpfr_set_nan(nan.*RepAccess::rep); JP(m1)[pb.rows[0]] = MpInterval(nan, nan); }
  capd_proof::require_finite_all(P, "P");
  for (int k = 1; k <= n; ++k) { capd::vectalg::Multipointer m = JP.first(k); do { for (int i = 0; i < 5; ++i) capd_proof::require_finite(JP(m)[i], "P jet"); } while (JP.hasNext(m)); }
  JP() = P;                                                                  // the value part (not used by the composite)
  JetT JR(5, 5, n); substitutionPowerSeries(JP, JL, JR, false);
  for (int k = 1; k <= n; ++k) { capd::vectalg::Multipointer m = JR.first(k); do { for (int i = 0; i < 5; ++i) capd_proof::require_finite(JR(m)[i], "Phi jet"); } while (JR.hasNext(m)); }
  JR() = P;
  secs = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
  return JR;
  };
  if (g_setcn == "rect2") { capd::MpCnRect2Set s(c, B5, r0, rem, n); return cnpass(s); }
  if (g_setcn == "pped2") { MpCnPped2Set s(c, B5, r0, rem, n); return cnpass(s); }
  throw std::runtime_error("setcn must be rect2|pped2");
}

// polynomials in s with interval coefficients
typedef std::vector<MpInterval> Poly;
static Poly pmul(const Poly& a, const Poly& b) { Poly r(a.size() + b.size() - 1, MpInterval(0)); for (size_t i = 0; i < a.size(); ++i) for (size_t j = 0; j < b.size(); ++j) r[i + j] += a[i] * b[j]; return r; }
static MpInterval pbound(const Poly& p, size_t from = 0) { MpInterval s(0); for (size_t k = from; k < p.size(); ++k) s += mag(p[k]); return s; }   // sup over [-1,1] of |sum_{k>=from}|
static MpInterval peval(const Poly& p, const MpInterval& s) { MpInterval r(0); for (size_t k = p.size(); k-- > 0;) r = r * s + p[k]; return r; }

// ---------------- option 1 (ROUTE3_D0_PREREG.md, amendment O1): Taylor models in s of the DERIVATIVES along the centre
// D[r][j] = d Phi_r / d u_j (r in the two output rows, j in {a, b}) and D'[r][j] = d/dbeta D[r][j] along u(s) = u0 + y(s),
// i.e. sum_c (d_c d_j Phi_r)(u(s)) u'_c(s) with u'(s) = (a'(beta), b'(beta), 1). For g = d^extra Phi_r:
//   g(u(s)) = sum_{|alpha|<=q} d^alpha g(u0)/alpha! y(s)^alpha + sum_{|alpha|=q+1} d^alpha g(xi)/alpha! y(s)^alpha,
// coefficients from the THIN jet, the Lagrange term from the SET jet over S (xi on the segment u0 -> u(s), inside S by
// the coverage gate); part1 = the s-degree > q part of the first sum (bounded on [-1, 1]). D' = sum_c h_c u'_c with
// h_c = d_c d_j Phi_r: the product with the exact polynomial u'_c is truncated at degree q, its tail bounded and added.
typedef std::map<std::vector<int>, MpInterval> CMap;
static double ifac(int n) { double r = 1; for (int i = 2; i <= n; ++i) r *= i; return r; }
static CMap cmap(const JetT& J, int row) { CMap M; M[std::vector<int>()] = J()[row];
  for (int k = 1; k <= (int)J.degree(); ++k) { capd::vectalg::Multipointer m = J.first(k);
    do { std::vector<int> ix = mpix(m); bool in3 = true; for (int x : ix) if (x > 2) in3 = false; if (in3) M[ix] = J(m)[row]; } while (J.hasNext(m)); }
  return M; }
static std::vector<int> ins(std::vector<int> v, int j) { v.push_back(j); std::sort(v.begin(), v.end()); return v; }
static MpInterval multfac(const std::vector<int>& v) { MpInterval r(1); for (int i = 0; i < 3; ++i) r = r * MpInterval(ifac((int)std::count(v.begin(), v.end(), i))); return r; }
static MpInterval deriv(const CMap& M, const std::vector<int>& m) {   // the true partial derivative d^m Phi (CAPD stores d^m Phi / m!)
  auto it = M.find(m); if (it == M.end()) throw std::runtime_error("jet order too low for a D/D' reading"); return it->second * multfac(m); }
static void tupl(int k, int lo, std::vector<int>& cur, std::vector<std::vector<int>>& out) {
  if ((int)cur.size() == k) { out.push_back(cur); return; } for (int x = lo; x < 3; ++x) { cur.push_back(x); tupl(k, x, cur, out); cur.pop_back(); } }
static std::vector<std::vector<int>> tuples(int k) { std::vector<std::vector<int>> out; std::vector<int> cur; tupl(k, 0, cur, out); return out; }
struct TMR { Poly T; MpInterval part1, part2; };
static TMR tmOf(const CMap& Mt, const CMap& Ms, const std::vector<int>& extra, int q, const Poly yv[3]) {
  auto coef = [&](const CMap& M, const std::vector<int>& ix) { std::vector<int> m = ix; for (int e : extra) m = ins(m, e); return deriv(M, m) / multfac(ix); };
  Poly full(1, coef(Mt, std::vector<int>()));
  for (int k = 1; k <= q; ++k) for (auto& ix : tuples(k)) { Poly term(1, coef(Mt, ix)); for (int x : ix) term = pmul(term, yv[x]);
    if (term.size() > full.size()) full.resize(term.size(), MpInterval(0)); for (size_t i = 0; i < term.size(); ++i) full[i] += term[i]; }
  TMR r; r.part1 = full.size() > (size_t)(q + 1) ? pbound(full, q + 1) : MpInterval(0); full.resize(q + 1, MpInterval(0)); r.T = full;
  MpInterval ymax[3] = {pbound(yv[0]), pbound(yv[1]), pbound(yv[2])}; r.part2 = MpInterval(0);
  for (auto& ix : tuples(q + 1)) { MpInterval t = mag(coef(Ms, ix)); for (int x : ix) t = t * ymax[x]; r.part2 += t; }
  return r; }
struct DTM { Poly T; MpInterval R, part1, part2, trunc; };
static DTM tmD(const CMap& Mt, const CMap& Ms, int j, int q, const Poly yv[3]) {
  TMR t = tmOf(Mt, Ms, std::vector<int>(1, j), q, yv); DTM d; d.T = t.T; d.part1 = t.part1; d.part2 = t.part2; d.trunc = MpInterval(0); d.R = t.part1 + t.part2; return d; }
static DTM tmDP(const CMap& Mt, const CMap& Ms, int j, int q, const Poly yv[3], const Poly up_[3]) {
  DTM d; d.T = Poly(q + 1, MpInterval(0)); d.part1 = d.part2 = d.trunc = d.R = MpInterval(0);
  for (int c = 0; c < 3; ++c) { std::vector<int> ex(1, j); ex = ins(ex, c); TMR h = tmOf(Mt, Ms, ex, q, yv);
    Poly P = pmul(h.T, up_[c]); for (int k = 0; k <= q && k < (int)P.size(); ++k) d.T[k] += P[k];
    MpInterval tr = P.size() > (size_t)(q + 1) ? pbound(P, q + 1) : MpInterval(0), su = pbound(up_[c]);
    d.part1 += h.part1 * su; d.part2 += h.part2 * su; d.trunc += tr; d.R += (h.part1 + h.part2) * su + tr; }
  return d; }
// Kepler (K1-D): the exact Taylor coefficients in s of D and D' (rows y, v_y; inputs x0, v0; mu = mu0 + h s), with a
// rigorous tail; kind 0 = D, 1 = D'. E has K + 1 entries; tail bounds sum_{k > K} |E_k|.
static void kepExact(int kind, int a, int j, const MpInterval& x0, const MpInterval& v0, const MpInterval& mu0, const MpInterval& h, int K, Poly& E, MpInterval& tail) {
  E.assign(K + 1, MpInterval(0)); tail = MpInterval(0); MpInterval rho = -h / mu0, ar = mag(rho), one(1);
  if (a == 0) {                                     // y = (x0 v0)^2 / mu
    MpInterval A = j == 0 ? MpInterval(2) * x0 * v0 * v0 : MpInterval(2) * x0 * x0 * v0;
    if (kind == 0) { MpInterval c0 = A / mu0, rk(1); for (int k = 0; k <= K; ++k) { E[k] = c0 * rk; rk = rk * rho; } tail = mag(c0) * mag(rk) / (one - ar); }
    else { MpInterval c0 = -A / (mu0 * mu0), rk(1); for (int k = 0; k <= K; ++k) { E[k] = c0 * MpInterval(k + 1) * rk; rk = rk * rho; }
      tail = mag(c0) * mag(rk) * (MpInterval(K + 2) - MpInterval(K + 1) * ar) / ((one - ar) * (one - ar)); }
  } else {                                          // v_y = v0 - mu / (x0 v0)
    MpInterval Bc = j == 0 ? one / (x0 * x0 * v0) : one / (x0 * v0 * v0);
    if (kind == 0) { E[0] = (j == 0 ? MpInterval(0) : one) + mu0 * Bc; if (K >= 1) E[1] = h * Bc; }
    else E[0] = Bc;
  }
}

int main(int argc, char** argv) {
  capd::multiPrec::MpReal::setDefaultPrecision(128);
  if (argc < 3) { std::cerr << "usage: d0_main {mn|kepler|coverplant|covercheck|nanplant|k4|diag|diag0|v8} SPEC\n"; return 2; }
  std::string mode = argv[1]; Spec S(argv[2]);
  try {
    bool kep = S.v("field")[0] == "kepler";
    Problem pb; pb.kepler = kep; pb.Tstop = S.q("Tstop"); pb.torder = S.i("torder"); pb.tol = S.d("tol");
    if (kep) { pb.secCoord = 0; pb.dir = capd::poincare::PlusMinus; pb.rows[0] = 1; pb.rows[1] = 3; }
    else { pb.secCoord = 1; pb.dir = capd::poincare::MinusPlus; pb.rows[0] = 0; pb.rows[1] = 2; }
    std::printf("RUN %s spec %s field %s prec 128 torder %d tol %.1e\n", mode.c_str(), argv[2], kep ? "kepler" : "mn", pb.torder, pb.tol); std::fflush(stdout);
    MpInterval w = S.q("w"), bbar = S.q("bbar"), h = w / MpInterval(2), rball = S.q("rball");
    int qc = S.i("qcentre");                                                 // degree of the centre polynomial
    Poly yv[3]; for (int j = 0; j < 2; ++j) { yv[j] = Poly(qc + 1, MpInterval(0)); MpInterval hk(1);
      for (int k = 1; k <= qc; ++k) { hk = hk * h; yv[j][k] = S.q(j == 0 ? "ca" : "cb", k) * hk; } }   // a_k (w/2)^k
    yv[2] = Poly(2, MpInterval(0)); yv[2][1] = h;
    IV u0(3); u0[0] = S.q("ca", 0); u0[1] = S.q("cb", 0); u0[2] = bbar;
    // the set S: um = u0, C3 = [[1,0,sa],[0,1,sb],[0,0,1]] with sa, sb the centre's beta-slopes, r3 from the coverage bound
    IM C3(3, 3); C3[0][0] = C3[1][1] = C3[2][2] = MpInterval(1); C3[0][2] = S.q("ca", 1); C3[1][2] = S.q("cb", 1);
    // t_j(s) = y_j(s) - slope_j (w/2) s, built COEFFICIENTWISE (2026-12-01 fix after K4): the slope term is subtracted from
    // the linear coefficient in interval arithmetic BEFORE any evaluation over s, so there is no dependency wrapping (the
    // earlier form evaluated y_j(sk) and slope_j (w/2) sk separately over each subinterval and subtracted them). The slope
    // C3[j][2] is the outward-rounded MPFR enclosure of the spec's exact decimal (Q), the same enclosure that defines the set.
    Poly tp[2]; for (int j = 0; j < 2; ++j) { tp[j] = yv[j]; if (tp[j].size() < 2) tp[j].resize(2, MpInterval(0)); tp[j][1] = tp[j][1] - C3[j][2] * h; }
    int nsub = S.i("nsub"); MpInterval tb[2] = {MpInterval(0), MpInterval(0)};
    for (int k = 0; k < nsub; ++k) {                                         // sup |t_j(s)| over [-1, 1]: interval Horner on each subinterval
      MpInterval lo = MpInterval(-1) + MpInterval(2 * k) / MpInterval(nsub), hi = MpInterval(-1) + MpInterval(2 * (k + 1)) / MpInterval(nsub);
      MpInterval sk(lo.leftBound(), hi.rightBound());
      for (int j = 0; j < 2; ++j) { MpInterval t = peval(tp[j], sk); t = mag(t); if (t.rightBound() > tb[j].rightBound()) tb[j] = t; }
    }
    IV r3(3); MpInterval marg = Q("1.000001");
    r3[0] = (tb[0] + rball) * marg; r3[1] = (tb[1] + rball) * marg; r3[2] = h * marg;
    if (S.kv.count("r3override")) { for (int i = 0; i < 3; ++i) r3[i] = S.q("r3override", i); std::printf("R3 OVERRIDE (K4 only)\n"); }
    if (mode == "coverplant") r3[2] = h / MpInterval(8);
    // coverage gate: |t(s)| + ball <= r3 componentwise, and |(w/2) s| <= r3[2]
    bool cover = (tb[0] + rball).rightBound() <= r3[0].leftBound() && (tb[1] + rball).rightBound() <= r3[1].leftBound() && h.rightBound() <= r3[2].leftBound();
    std::printf("COVERAGE %s ; sup|t_a| %s sup|t_b| %s ball %s ; r3 %s %s %s\n", cover ? "OK" : "REFUSED", up(tb[0]).c_str(), up(tb[1]).c_str(), up(rball).c_str(), up(r3[0]).c_str(), up(r3[1]).c_str(), up(r3[2]).c_str());
    if (mode == "coverplant") { std::printf("RESULT coverplant %s\n", cover ? "NOT_FIRED" : "FIRED"); return 0; }
    if (mode == "covercheck") { std::printf("RESULT covercheck %s\n", cover ? "ACCEPTED" : "REFUSED"); return 0; }   // K5 / K6 and the Stage A re-measure
    if (!cover) { std::printf("RESULT d0 REFUSED (coverage)\n"); return 3; }

    int qthin = S.i("qthin"); std::vector<int> nset; for (auto& s_ : S.v("nset")) if (s_ != "none") nset.push_back(std::stoi(s_));
    IV z3(3); for (int i = 0; i < 3; ++i) z3[i] = MpInterval(0);
    double sec; bool plant = mode == "nanplant";
    std::map<std::string, std::string> loads; if (S.kv.count("load")) { auto& L_ = S.v("load"); for (size_t i = 0; i + 1 < L_.size(); i += 2) loads[L_[i]] = L_[i + 1]; }
    std::string dump = S.kv.count("dump") ? S.v("dump")[0] : "";
    if (S.kv.count("diagT")) { if (mode != "diag" && mode != "diag0") throw std::runtime_error("diagT is for diag modes only"); g_hasT = true; g_diagT = S.q("diagT"); std::printf("DIAGT %s\n", S.v("diagT")[0].c_str()); }
    if (S.kv.count("zeroseed")) { if (mode != "diag" && mode != "diag0") throw std::runtime_error("zeroseed is for diag modes only"); g_zeroseed = true; }
    if (S.kv.count("set0")) { if (mode != "diag0") throw std::runtime_error("set0 is for diag0 only"); g_set0 = S.v("set0")[0]; }
    if (S.kv.count("setcn")) { if (mode == "diag0") throw std::runtime_error("setcn is for C^n modes"); g_setcn = S.v("setcn")[0]; }
    if (mode == "diag0") { g_diag0 = true; phiJet(pb, nset.at(0), u0, C3, r3, false, sec); return 0; }
    if (mode == "diag") {                                                    // A2: one set pass with width prints; no R, no cost reading
      g_diag = true; int nn = nset.at(0); JetT JS = phiJet(pb, nn, u0, C3, r3, false, sec);
      std::printf("PASS diag set order %d wall %.1f s\n", nn, sec);
      if (S.kv.count("printjet")) for (int a = 0; a < 2; ++a) for (int k = 1; k <= nn; ++k) { capd::vectalg::Multipointer m = JS.first(k);
        do { std::vector<int> ix = mpix(m); bool in3 = true; for (int x : ix) if (x > 2) in3 = false; if (!in3) continue;
          std::string t; for (int x : ix) t += std::to_string(x);
          std::printf("SETDER n %d row %d idx %s %s\n", nn, a, t.c_str(), ee(JS(m)[pb.rows[a]] * MpInterval((double)m.factorial())).c_str()); } while (JS.hasNext(m)); }
      if (dump != "") dumpJet(JS, dump + "_set" + std::to_string(nn) + ".jet");
      std::printf("RESULT d0 diag DONE (diagnostic only: no reading)\n"); return 0;
    }
    JetT JT(5, 5, qthin); std::string tk = "thin" + std::to_string(qthin);
    if (loads.count(tk)) { JT = loadJet(loads[tk], qthin); std::printf("LOADED thin order %d from %s\n", qthin, loads[tk].c_str()); }
    else { JT = phiJet(pb, qthin, u0, C3, z3, plant, sec); std::printf("PASS thin order %d wall %.1f s\n", qthin, sec); }
    if (dump != "") { dumpJet(JT, dump + "_" + tk + ".jet"); std::printf("DUMPED %s_%s.jet\n", dump.c_str(), tk.c_str()); }
    std::fflush(stdout);
    if (mode == "k4" || S.kv.count("printjet")) {                            // true derivatives of the two output rows (K4)
      for (int a = 0; a < 2; ++a) for (int k = 1; k <= qthin; ++k) { capd::vectalg::Multipointer m = JT.first(k);
        do { std::vector<int> ix = mpix(m); bool in3 = true; for (int x : ix) if (x > 2) in3 = false; if (!in3) continue;
          std::string t; for (int x : ix) t += std::to_string(x);
          std::printf("THINDER row %d idx %s %s\n", a, t.c_str(), ee(JT(m)[pb.rows[a]] * MpInterval((double)m.factorial())).c_str()); } while (JT.hasNext(m)); }
    }
    if (mode == "v8") {                                                        // option 1, K-v8: v_8 = D_8^-1 v_9 and D'_8 v_8 vs D5d's VTERM 8
      if (qthin < 2) throw std::runtime_error("v8 needs qthin >= 2");
      CMap Mr[2] = {cmap(JT, pb.rows[0]), cmap(JT, pb.rows[1])}; MpInterval xp[3] = {S.q("xprime", 0), S.q("xprime", 1), MpInterval(1)};
      IM D(2, 2), DP(2, 2);
      for (int r = 0; r < 2; ++r) for (int j = 0; j < 2; ++j) { D[r][j] = deriv(Mr[r], std::vector<int>(1, j)); MpInterval t(0);
        for (int c = 0; c < 3; ++c) t += deriv(Mr[r], ins(std::vector<int>(1, j), c)) * xp[c]; DP[r][j] = t; }
      IV v9(2), vt(2); for (int i = 0; i < 2; ++i) { v9[i] = S.q("v9", 2 * i) + sym(S.q("v9", 2 * i + 1) / MpInterval(2)); vt[i] = S.q("vt8", 2 * i) + sym(S.q("vt8", 2 * i + 1) / MpInterval(2)); }
      MpInterval det = D[0][0] * D[1][1] - D[0][1] * D[1][0];
      IV v8(2); v8[0] = (D[1][1] * v9[0] - D[0][1] * v9[1]) / det; v8[1] = (-D[1][0] * v9[0] + D[0][0] * v9[1]) / det;
      IV a(2); for (int r = 0; r < 2; ++r) a[r] = DP[r][0] * v8[0] + DP[r][1] * v8[1];
      for (int r = 0; r < 2; ++r) for (int j = 0; j < 2; ++j) std::printf("KV8 D %d %d %s w %s ; DP %d %d %s w %s\n", r, j, ee(D[r][j]).c_str(), up(MpInterval(D[r][j].rightBound() - D[r][j].leftBound())).c_str(), r, j, ee(DP[r][j]).c_str(), up(MpInterval(DP[r][j].rightBound() - DP[r][j].leftBound())).c_str());
      std::printf("KV8 det %s\nKV8 v8 %s %s w %s %s ; L1 %s\n", ee(det).c_str(), ee(v8[0]).c_str(), ee(v8[1]).c_str(), up(MpInterval(v8[0].rightBound() - v8[0].leftBound())).c_str(), up(MpInterval(v8[1].rightBound() - v8[1].leftBound())).c_str(), up(mag(v8[0]) + mag(v8[1])).c_str());
      bool pass = true; for (int r = 0; r < 2; ++r) { MpInterval m(a[r].mid().leftBound()); bool in = vt[r].leftBound() <= m.leftBound() && m.rightBound() <= vt[r].rightBound(); if (!in) pass = false;
        std::printf("KV8 a %d %s w %s ; D5d VTERM8 [%s] : %s\n", r, ee(a[r]).c_str(), up(MpInterval(a[r].rightBound() - a[r].leftBound())).c_str(), (ee(MpInterval(vt[r].leftBound())) + " , " + ee(MpInterval(vt[r].rightBound()))).c_str(), in ? "inside" : "OUTSIDE"); }
      std::printf("KV8 READING %s (mid of D'_8 v_8 inside D5d's VTERM 8 enclosure in both components)\n", pass ? "PASS" : "FAIL");
      std::printf("RESULT d0 v8 DONE\n"); return 0;
    }
    // T_q and part1 for every q <= qthin, from the thin jet
    std::vector<Poly> Tsum(2);                                               // per q we rebuild (q small)
    std::vector<JetT> setJets; std::vector<int> setOrd;
    for (int nn : nset) {
      int q = nn - 1; if (q > qthin) throw std::runtime_error("set order exceeds thin order + 1");
      JetT JS(5, 5, nn); std::string sk_ = "set" + std::to_string(nn);
      if (loads.count(sk_)) { JS = loadJet(loads[sk_], nn); std::printf("LOADED set order %d from %s\n", nn, loads[sk_].c_str()); }
      else { JS = phiJet(pb, nn, u0, C3, r3, false, sec); std::printf("PASS set order %d wall %.1f s\n", nn, sec); }
      if (dump != "") { dumpJet(JS, dump + "_" + sk_ + ".jet"); std::printf("DUMPED %s_%s.jet\n", dump.c_str(), sk_.c_str()); }
      std::fflush(stdout);
      setJets.push_back(JS); setOrd.push_back(nn);
      if (mode == "k4" || S.kv.count("printjet")) {
        for (int a = 0; a < 2; ++a) for (int k = 1; k <= nn; ++k) { capd::vectalg::Multipointer m = JS.first(k);
          do { std::vector<int> ix = mpix(m); bool in3 = true; for (int x : ix) if (x > 2) in3 = false; if (!in3) continue;
            std::string t; for (int x : ix) t += std::to_string(x);
            std::printf("SETDER n %d row %d idx %s %s\n", nn, a, t.c_str(), ee(JS(m)[pb.rows[a]] * MpInterval((double)m.factorial())).c_str()); } while (JS.hasNext(m)); }
      }
      for (int a = 0; a < 2; ++a) {
        int row = pb.rows[a]; Poly full(1, JT()[row]);                       // sum over |alpha| <= q of c_alpha y^alpha
        for (int k = 1; k <= q; ++k) { capd::vectalg::Multipointer m = JT.first(k);
          do { std::vector<int> ix = mpix(m); bool in3 = true; for (int x : ix) if (x > 2) in3 = false; if (!in3) continue;
            Poly term(1, JT(m)[row]); for (int x : ix) term = pmul(term, yv[x]);
            if (term.size() > full.size()) full.resize(term.size(), MpInterval(0)); for (size_t i = 0; i < term.size(); ++i) full[i] += term[i];
          } while (JT.hasNext(m)); }
        MpInterval part1 = full.size() > (size_t)(q + 1) ? pbound(full, q + 1) : MpInterval(0);
        MpInterval part2(0); MpInterval ymax[3] = {pbound(yv[0]), pbound(yv[1]), pbound(yv[2])};
        capd::vectalg::Multipointer m = JS.first(q + 1);
        do { std::vector<int> ix = mpix(m); bool in3 = true; for (int x : ix) if (x > 2) in3 = false; if (!in3) continue;
          MpInterval t = mag(JS(m)[row]); for (int x : ix) t = t * ymax[x]; part2 += t; } while (JS.hasNext(m));
        MpInterval ball(0); capd::vectalg::Multipointer m1 = JS.first(1);
        do { int j = m1[0]; if (j < 2) ball += mag(JS(m1)[row]) * rball; } while (JS.hasNext(m1));
        MpInterval Rq = part1 + part2;
        std::printf("REM q %d row %d R %s part1 %s part2 %s ball %s\n", q, a, up(Rq).c_str(), up(part1).c_str(), up(part2).c_str(), up(ball).c_str());
        for (int k = 0; k <= q && k < (int)full.size(); ++k) std::printf("TCOEF q %d row %d k %d %s\n", q, a, k, ee(full[k]).c_str());
        if (kep) {   // K1 (registered: start (1, 0), velocity (0, 1.2), mu = 1 + beta; the centre is constant, so y(s) = (h_w s) in beta only)
          // exact composite: y(s) = H^2 / mu(s), v_y(s) = v0 - mu(s) / H, H = x0 v0, mu(s) = mu0 + h_w s. Exact Taylor coefficients E_k
          // (interval) to degree K and a rigorous tail bound; PASS iff E_k meets T_k for k <= q, and sup|sum_{k>q} E_k s^k| + tail <= R.
          MpInterval x0 = u0[0], v0 = u0[1], Hh = x0 * v0, mu0 = MpInterval(1) + bbar, rho = -h / mu0; int K = q + 40;
          Poly E(K + 1, MpInterval(0)); MpInterval tail(0);
          if (a == 0) { MpInterval c0 = Hh * Hh / mu0, rk(1); for (int k = 0; k <= K; ++k) { E[k] = c0 * rk; rk = rk * rho; }
                        MpInterval ar = mag(rho); tail = mag(c0) * mag(rk) / (MpInterval(1) - ar); }
          else { E[0] = v0 - mu0 / Hh; E[1] = -h / Hh; }
          bool shifted = S.kv.count("k1shift") > 0; MpInterval wsum(0); for (int k = 0; k <= q && k < (int)full.size(); ++k) wsum += full[k] - full[k];
          if (shifted) E[0] = E[0] + MpInterval(10) * (Rq + mag(wsum) + MpInterval(Q("1e-30")));
          bool coef_ok = true;
          for (int k = 0; k <= q; ++k) { MpInterval Tk = k < (int)full.size() ? full[k] : MpInterval(0);
            bool meets = !(E[k].rightBound() < Tk.leftBound() || E[k].leftBound() > Tk.rightBound()); if (!meets) coef_ok = false;
            std::printf("K1COEF q %d row %d k %d exact %s T %s %s\n", q, a, k, ee(E[k]).c_str(), ee(Tk).c_str(), meets ? "meets" : "DISJOINT"); }
          MpInterval trunc = pbound(E, q + 1) + tail; bool rem_ok = trunc.leftBound() <= Rq.rightBound();   // R must dominate the exact truncation
          bool pass = coef_ok && rem_ok;
          std::printf("K1 q %d row %d %s : coefficients %s ; exact truncation %s vs R %s : %s\n", q, a,
                      shifted ? "SHIFTED (must be EXCLUDED)" : "EXACT (must be CONTAINED)", coef_ok ? "meet" : "DISJOINT",
                      up(trunc).c_str(), up(Rq).c_str(), pass ? "CONTAINED" : "EXCLUDED");
        }
      }
    }
    if (S.kv.count("dread") && !setJets.empty()) {                            // option 1: D and D' Taylor models (amendment O1)
      size_t im = 0; for (size_t i = 1; i < setOrd.size(); ++i) if (setOrd[i] > setOrd[im]) im = i;
      const JetT& JSm = setJets[im]; int ns = setOrd[im];
      Poly up_[3]; for (int j = 0; j < 2; ++j) { up_[j] = Poly(std::max(qc, 1), MpInterval(0)); MpInterval hk(1);
        for (int k = 1; k <= qc; ++k) { up_[j][k - 1] = MpInterval(k) * S.q(j == 0 ? "ca" : "cb", k) * hk; hk = hk * h; } }
      up_[2] = Poly(1, MpInterval(1));
      int qD = std::min(qthin - 1, ns - 2), qP = std::min(qthin - 2, ns - 3);
      std::printf("DREAD set order %d thin order %d : D degrees 1..%d, D' degrees 1..%d\n", ns, qthin, qD, qP);
      bool kshift = S.kv.count("k1shift") > 0;
      for (int a = 0; a < 2; ++a) { CMap Mt = cmap(JT, pb.rows[a]), Ms = cmap(JSm, pb.rows[a]);
        for (int j = 0; j < 2; ++j) {
          for (int kind = 0; kind < 2; ++kind) for (int q = 1; q <= (kind == 0 ? qD : qP); ++q) {
            DTM d = kind == 0 ? tmD(Mt, Ms, j, q, yv) : tmDP(Mt, Ms, j, q, yv, up_);
            std::printf("%s q %d row %d j %d R %s part1 %s part2 %s trunc %s T", kind == 0 ? "REMD" : "REMDP", q, a, j, up(d.R).c_str(), up(d.part1).c_str(), up(d.part2).c_str(), up(d.trunc).c_str());
            for (int k = 0; k <= q; ++k) std::printf(" %s", ee(d.T[k]).c_str()); std::printf("\n");
            if (kep) { Poly E; MpInterval tail; int K = q + 40; kepExact(kind, a, j, u0[0], u0[1], MpInterval(1) + bbar, h, K, E, tail);
              if (kshift) E[0] = E[0] + MpInterval(10) * (d.R + Q("1e-30"));
              bool cm = true; for (int k = 0; k <= q; ++k) { bool meets = !(E[k].rightBound() < d.T[k].leftBound() || E[k].leftBound() > d.T[k].rightBound()); if (!meets) cm = false; }
              MpInterval trunc = pbound(E, q + 1) + tail; bool rok = trunc.leftBound() <= d.R.rightBound();
              std::printf("K1D %s q %d row %d j %d %s : coefficients %s ; exact truncation %s vs R %s : %s\n", kind == 0 ? "D" : "DP", q, a, j,
                          kshift ? "SHIFTED (must be EXCLUDED)" : "EXACT (must be CONTAINED)", cm ? "meet" : "DISJOINT", up(trunc).c_str(), up(d.R).c_str(), (cm && rok) ? "CONTAINED" : "EXCLUDED"); }
          }
          MpInterval bD(0), bP(0);                                             // descriptive: sensitivity to the node ball (rball)
          for (int jp = 0; jp < 2; ++jp) { bD += mag(deriv(Ms, ins(std::vector<int>(1, j), jp))) * rball;
            if (ns >= 3) for (int c = 0; c < 3; ++c) bP += mag(deriv(Ms, ins(ins(std::vector<int>(1, j), jp), c))) * pbound(up_[c]) * rball; }
          std::printf("BALLD row %d j %d D %s DP %s (at rball)\n", a, j, up(bD).c_str(), up(bP).c_str());
        } }
    }
    std::printf("RESULT d0 %s DONE\n", mode.c_str());
  } catch (std::exception& ex) { std::printf("RESULT d0 %s REFUSED_OR_ERROR %s\n", mode.c_str(), ex.what()); return 4; }
  return 0;
}
