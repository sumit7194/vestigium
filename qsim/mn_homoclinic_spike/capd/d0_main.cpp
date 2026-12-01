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
  capd::MpICnOdeSolver solver(f, pb.torder); solver.setAbsoluteTolerance(pb.tol); solver.setRelativeTolerance(pb.tol);
  capd::MpICnTimeMap tm(solver); capd::MpCnRect2Set s(c, B5, r0, rem, n); MpInterval T = pb.Tstop; tm(T, s);
  IV cS = (IV)s; MpInterval sc = cS[pb.secCoord];                         // must be strictly on the approach side at Tstop
  bool ok = pb.dir == capd::poincare::MinusPlus ? sc.rightBound() < 0 : sc.leftBound() > 0;
  if (!ok) throw std::runtime_error("section coordinate at Tstop not certified on the approach side");
  capd::MpICoordinateSection section(5, pb.secCoord); capd::MpICnPoincareMap pm(solver, section, pb.dir);
  JetT phi(5, n); MpInterval rtt; IV P = pm(s, phi, rtt); JetT JP = pm.computeDP(phi);
  if (plantNaN) { capd::vectalg::Multipointer m1 = JP.first(1); R nan; mpfr_set_nan(nan.*RepAccess::rep); JP(m1)[pb.rows[0]] = MpInterval(nan, nan); }
  capd_proof::require_finite_all(P, "P");
  for (int k = 1; k <= n; ++k) { capd::vectalg::Multipointer m = JP.first(k); do { for (int i = 0; i < 5; ++i) capd_proof::require_finite(JP(m)[i], "P jet"); } while (JP.hasNext(m)); }
  JP() = P;                                                                  // the value part (not used by the composite)
  JetT JR(5, 5, n); substitutionPowerSeries(JP, JL, JR, false);
  for (int k = 1; k <= n; ++k) { capd::vectalg::Multipointer m = JR.first(k); do { for (int i = 0; i < 5; ++i) capd_proof::require_finite(JR(m)[i], "Phi jet"); } while (JR.hasNext(m)); }
  JR() = P;
  secs = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
  return JR;
}

// polynomials in s with interval coefficients
typedef std::vector<MpInterval> Poly;
static Poly pmul(const Poly& a, const Poly& b) { Poly r(a.size() + b.size() - 1, MpInterval(0)); for (size_t i = 0; i < a.size(); ++i) for (size_t j = 0; j < b.size(); ++j) r[i + j] += a[i] * b[j]; return r; }
static MpInterval pbound(const Poly& p, size_t from = 0) { MpInterval s(0); for (size_t k = from; k < p.size(); ++k) s += mag(p[k]); return s; }   // sup over [-1,1] of |sum_{k>=from}|
static MpInterval peval(const Poly& p, const MpInterval& s) { MpInterval r(0); for (size_t k = p.size(); k-- > 0;) r = r * s + p[k]; return r; }

int main(int argc, char** argv) {
  capd::multiPrec::MpReal::setDefaultPrecision(128);
  if (argc < 3) { std::cerr << "usage: d0_main {mn|kepler|coverplant|covercheck|nanplant|k4} SPEC\n"; return 2; }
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
    JetT JT = phiJet(pb, qthin, u0, C3, z3, plant, sec);
    std::printf("PASS thin order %d wall %.1f s\n", qthin, sec); std::fflush(stdout);
    if (mode == "k4" || S.kv.count("printjet")) {                            // true derivatives of the two output rows (K4)
      for (int a = 0; a < 2; ++a) for (int k = 1; k <= qthin; ++k) { capd::vectalg::Multipointer m = JT.first(k);
        do { std::vector<int> ix = mpix(m); bool in3 = true; for (int x : ix) if (x > 2) in3 = false; if (!in3) continue;
          std::string t; for (int x : ix) t += std::to_string(x);
          std::printf("THINDER row %d idx %s %s\n", a, t.c_str(), ee(JT(m)[pb.rows[a]] * MpInterval((double)m.factorial())).c_str()); } while (JT.hasNext(m)); }
    }
    // T_q and part1 for every q <= qthin, from the thin jet
    std::vector<Poly> Tsum(2);                                               // per q we rebuild (q small)
    for (int nn : nset) {
      int q = nn - 1; if (q > qthin) throw std::runtime_error("set order exceeds thin order + 1");
      JetT JS = phiJet(pb, nn, u0, C3, r3, false, sec);
      std::printf("PASS set order %d wall %.1f s\n", nn, sec); std::fflush(stdout);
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
    std::printf("RESULT d0 %s DONE\n", mode.c_str());
  } catch (std::exception& ex) { std::printf("RESULT d0 %s REFUSED_OR_ERROR %s\n", mode.c_str(), ex.what()); return 4; }
  return 0;
}
