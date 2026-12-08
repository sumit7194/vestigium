// O1 wrap log (O1_WRAP_LOG_PREREG.md, registered ac6a41e). DIAGNOSTIC ONLY: MPFR interval sets, every step logged, no
// reading or claim is taken from the set itself. Claude Opus 5.5 (Quantum), 2026-12-08.
// The start set is d0_main's (phiJet, ff53963 source in d0_main.cpp): u = um + C3 t, |t_i| <= r3_i, lifted by mn_lift5;
// c = mid lift, B5 = mid(DL C5), r0 = (r3, 0, 0), rem = the lift remainder. Only the set type and the logging differ.
// Usage: wrap_main {c0|c1|cn} SPEC [order]     (cn: MpCnPped2Set, O1's set; order default 2)
// Lines: WRAPLOG (one per accepted step, flushed), WRAPEND / WRAPFAIL, RESULT.
// No watchdog, no caps (no-hard-caps rule).
#include "capd/capdlib.h"
#include "capd/mpcapdlib.h"
#include <gmp.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include "capd/dynset/CnRect2Set.hpp"
typedef capd::dynset::CnRect2Set<capd::MpIMatrix, capd::dynset::FactorReorganization<capd::dynset::InverseQRPolicy<>>> MpCnPped2Set;
#include "proof_guard.h"
using capd::MpInterval; using capd::autodiff::Node; typedef capd::MpFloat R; typedef capd::MpIVector IV; typedef capd::MpIMatrix IM;
struct RepAccess : capd::multiPrec::MpReal { static constexpr auto rep = &RepAccess::mpfr_rep; };
static MpInterval Q(const std::string& s0) {          // as d0_main: decimal or rational string -> exact rational, outward-rounded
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
static MpInterval mag(const MpInterval& a) { R l = a.leftBound(), h = a.rightBound(); if (l < 0) l = -l; if (h < 0) h = -h; return MpInterval(l > h ? l : h); }
static MpInterval sym(const MpInterval& r) { return MpInterval(-r.rightBound(), r.rightBound()); }
static double dU(const R& x) { return mpfr_get_d(x.*RepAccess::rep, MPFR_RNDU); }
static double dD(const R& x) { return mpfr_get_d(x.*RepAccess::rep, MPFR_RNDD); }
static double dN(const R& x) { return mpfr_get_d(x.*RepAccess::rep, MPFR_RNDN); }
static double wid(const MpInterval& x) { R w = x.rightBound() - x.leftBound(); return dU(w); }
static double amag(const MpInterval& x) { return dU(mag(x).rightBound()); }
static double midd(const MpInterval& x) { return dN(x.mid().leftBound()); }

struct Spec { std::map<std::string, std::vector<std::string>> kv;
  Spec(const char* fn) { std::ifstream in(fn); if (!in) throw std::runtime_error("cannot open spec"); std::string ln;
    while (std::getline(in, ln)) { std::istringstream is(ln); std::string k, v; if (!(is >> k) || k[0] == '#') continue; while (is >> v) kv[k].push_back(v); } }
  const std::vector<std::string>& v(const std::string& k) const { auto it = kv.find(k); if (it == kv.end()) throw std::runtime_error("spec key missing: " + k); return it->second; }
  MpInterval q(const std::string& k, size_t i = 0) const { return Q(v(k).at(i)); }
  int i(const std::string& k) const { return std::stoi(v(k).at(0)); }
  double d(const std::string& k) const { return std::stod(v(k).at(0)); }
};

inline Node mn_exp(const Node& a) { return capd_proof::node_exp(a); }
inline MpInterval mn_exp(const MpInterval& a) { return exp(a); }
#include "gen/mn_field.h"
void mn_vf5(Node, Node in[], int, Node o[], int, Node par[], int) {   // as d0_main
  Node c[5] = {par[0], par[1], in[4], par[2], par[3]}; mn_field<Node>(in, o, c); o[4] = par[4];
}
void mn_lift5(Node, Node in[], int, Node o[], int, Node par[], int) {
  Node c[5] = {par[0], par[1], in[2], par[2], par[3]}; Node xy[2] = {in[0], par[4]}, g[3]; mn_lift<Node>(xy, g, c);
  o[0] = in[0]; o[1] = par[4]; o[2] = in[1]; o[3] = sqrt((-1 - g[0] * in[1] * in[1] - 2 * g[2]) / g[1]); o[4] = in[2];
}
static void mn_setpar(capd::MpIMap& f) {
  f.setParameter(0, Q("4")); f.setParameter(1, Q("-1/3")); f.setParameter(2, Q("0.93528150456799871854"));
  f.setParameter(3, Q("12.972532035607280691")); f.setParameter(4, MpInterval(0));
}

// singular values (max, min) of a rows x cols double matrix: one-sided Jacobi (Hestenes), descriptive only
static void svd(std::vector<std::vector<double>> A, double& smax, double& smin) {
  int m = A.size(), n = A[0].size();
  for (int sweep = 0; sweep < 60; ++sweep) { double off = 0;
    for (int p = 0; p < n; ++p) for (int q = p + 1; q < n; ++q) { double a = 0, b = 0, c = 0;
      for (int i = 0; i < m; ++i) { a += A[i][p] * A[i][p]; b += A[i][q] * A[i][q]; c += A[i][p] * A[i][q]; }
      if (std::fabs(c) <= 1e-300 || std::fabs(c) <= 1e-15 * std::sqrt(a * b)) continue; off = std::max(off, std::fabs(c) / std::sqrt(a * b));
      double z = (b - a) / (2 * c), t = (z >= 0 ? 1 : -1) / (std::fabs(z) + std::sqrt(1 + z * z)), cs = 1 / std::sqrt(1 + t * t), sn = cs * t;
      for (int i = 0; i < m; ++i) { double x = A[i][p], y = A[i][q]; A[i][p] = cs * x - sn * y; A[i][q] = sn * x + cs * y; } }
    if (off < 1e-15) break; }
  smax = 0; smin = INFINITY; for (int j = 0; j < n; ++j) { double s = 0; for (int i = 0; i < m; ++i) s += A[i][j] * A[i][j]; s = std::sqrt(s); smax = std::max(smax, s); smin = std::min(smin, s); }
}
static std::vector<std::vector<double>> midm(const IM& M, int rows, const std::vector<int>& cols) {
  std::vector<std::vector<double>> A(rows, std::vector<double>(cols.size())); for (int i = 0; i < rows; ++i) for (size_t j = 0; j < cols.size(); ++j) A[i][j] = midd(M[i][cols[j]]); return A;
}
static void t6range(const IV& v, double& lo, double& hi) { MpInterval t = v[0] * v[0] - MpInterval(1) + v[1] * v[1]; lo = dD(t.leftBound()); hi = dU(t.rightBound()); }

// common C0-part line for the doubleton sets (C0 and C1)
template <class SetT> static void logC0(const char* tag, long st, double t, double h, const SetT& s, const char* extra) {
  IV v = (IV)s; IV x = s.get_x(); IM C = s.get_C(); IV r0 = s.get_r0(); IM B = s.get_B(); IV r = s.get_r(); IV Br = B * r;
  std::printf("WRAPLOG %s step %ld t %.6f h %.4e ctr", tag, st, t, h); for (int i = 0; i < 4; ++i) std::printf(" %.12e", midd(x[i]));
  std::printf(" hull"); for (int i = 0; i < 4; ++i) std::printf(" %.4e", wid(v[i]));
  std::printf(" seed"); for (int i = 0; i < 4; ++i) { double a = 0; for (int j = 0; j < 5; ++j) a += std::fabs(midd(C[i][j])) * 2 * dU(r0[j].rightBound()); std::printf(" %.4e", a); }
  std::printf(" dirt"); for (int i = 0; i < 4; ++i) std::printf(" %.4e", wid(Br[i]));
  double rmax = 0; for (int i = 0; i < 5; ++i) rmax = std::max(rmax, amag(r[i])); std::printf(" rmax %.4e", rmax);
  double cmx, cmn, bmx, bmn; svd(midm(C, 5, {0, 1, 2}), cmx, cmn); svd(midm(B, 5, {0, 1, 2, 3, 4}), bmx, bmn);
  std::printf(" Csv %.4e %.4e Ccond %.4e Bsv %.4e %.4e Bcond %.4e", cmx, cmn, cmx / cmn, bmx, bmn, bmx / bmn);
  double rw = 0, jw = 0; for (int i = 0; i < 5; ++i) { rw = std::max(rw, wid(s.rem[i])); for (int j = 0; j < 5; ++j) jw = std::max(jw, wid(s.jacPhi[i][j])); }
  std::printf(" remw %.4e jacw %.4e", rw, jw);
  double lo, hi; t6range(v, lo, hi); std::printf(" t6 %.6e %.6e%s\n", lo, hi, extra); std::fflush(stdout);
}

int main(int argc, char** argv) {
  if (argc < 3) { std::fprintf(stderr, "usage: wrap_main {c0|c1|cn} SPEC [order]\n"); return 2; }
  std::string mode = argv[1]; int order = argc > 3 ? std::atoi(argv[3]) : 2;
  auto T0 = std::chrono::steady_clock::now(); long st = 0; double tp = 0;
  try {
    Spec S(argv[2]); MpInterval Tstop = S.q("Tstop"); int torder = S.i("torder"); double tol = S.d("tol");
    std::printf("RUN wrap %s spec %s order %d torder %d tol %.1e prec 128\n", mode.c_str(), argv[2], order, torder, tol); std::fflush(stdout);
    // ---- the start set, exactly as d0_main's phiJet (coverage gate as d0_main's main)
    MpInterval w = S.q("w"), bbar = S.q("bbar"), h = w / MpInterval(2), rball = S.q("rball"); int qc = S.i("qcentre");
    std::vector<MpInterval> yv[2]; for (int j = 0; j < 2; ++j) { yv[j].assign(qc + 1, MpInterval(0)); MpInterval hk(1);
      for (int k = 1; k <= qc; ++k) { hk = hk * h; yv[j][k] = S.q(j == 0 ? "ca" : "cb", k) * hk; } }
    IV u0(3); u0[0] = S.q("ca", 0); u0[1] = S.q("cb", 0); u0[2] = bbar;
    IM C3(3, 3); C3[0][0] = C3[1][1] = C3[2][2] = MpInterval(1); C3[0][2] = S.q("ca", 1); C3[1][2] = S.q("cb", 1);
    std::vector<MpInterval> tp_[2]; for (int j = 0; j < 2; ++j) { tp_[j] = yv[j]; tp_[j][1] = tp_[j][1] - C3[j][2] * h; }
    int nsub = S.i("nsub"); MpInterval tb[2] = {MpInterval(0), MpInterval(0)};
    for (int k = 0; k < nsub; ++k) { MpInterval lo = MpInterval(-1) + MpInterval(2 * k) / MpInterval(nsub), hi = MpInterval(-1) + MpInterval(2 * (k + 1)) / MpInterval(nsub);
      MpInterval sk(lo.leftBound(), hi.rightBound());
      for (int j = 0; j < 2; ++j) { MpInterval r_(0); for (size_t q = tp_[j].size(); q-- > 0;) r_ = r_ * sk + tp_[j][q]; r_ = mag(r_); if (r_.rightBound() > tb[j].rightBound()) tb[j] = r_; } }
    IV r3(3); MpInterval marg = Q("1.000001"); r3[0] = (tb[0] + rball) * marg; r3[1] = (tb[1] + rball) * marg; r3[2] = h * marg;
    std::printf("R3 %.4e %.4e %.4e\n", dU(r3[0].rightBound()), dU(r3[1].rightBound()), dU(r3[2].rightBound()));
    capd::MpIMap L(mn_lift5, 5, 5, 5, 1); mn_setpar(L);
    IV rt(3); for (int i = 0; i < 3; ++i) rt[i] = sym(r3[i]);
    IV U3 = u0 + C3 * rt; IV U(5), um5(5); for (int i = 0; i < 3; ++i) { U[i] = U3[i]; um5[i] = u0[i]; } U[3] = U[4] = um5[3] = um5[4] = MpInterval(0);
    IM DLm(5, 5); IV xm = L(um5, DLm); IM DLU(5, 5); L(U, DLU);
    IM C5(5, 5); for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) C5[i][j] = C3[i][j];
    IM Bm = DLm * C5; IM B5(5, 5); for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) B5[i][j] = MpInterval(Bm[i][j].mid().leftBound());
    IV c(5); for (int i = 0; i < 5; ++i) c[i] = MpInterval(xm[i].mid().leftBound());
    IV r0(5); for (int i = 0; i < 3; ++i) r0[i] = rt[i]; r0[3] = r0[4] = MpInterval(0);
    IV rem = (xm - c) + (DLU * C5 - B5) * r0;
    capd_proof::require_finite_all(rem, "lifted set remainder");
    if (mode == "c0" || mode == "c1") {
      capd::MpIMap f(mn_vf5, 5, 5, 5, 1); mn_setpar(f); capd::MpIOdeSolver solver(f, torder); solver.setAbsoluteTolerance(tol); solver.setRelativeTolerance(tol);
      capd::MpITimeMap tm(solver); tm.stopAfterStep(true);
      auto run = [&](auto& s, auto extra) {
        logC0("start", 0, 0.0, 0.0, s, extra(s).c_str());
        do { tm(Tstop, s); ++st; double tc = dU(tm.getCurrentTime().rightBound()); logC0("step", st, tc, tc - tp, s, extra(s).c_str()); tp = tc; } while (!tm.completed()); };
      if (mode == "c0") { capd::MpC0Pped2Set s(c, B5, r0, rem); run(s, [](const capd::MpC0Pped2Set&) { return std::string(); }); }
      else { capd::MpC1Pped2Set s(c, B5, r0, rem);
        run(s, [](const capd::MpC1Pped2Set& z) { IM D = (IM)z; double dw = 0, jr = 0; for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) { dw = std::max(dw, wid(D[i][j])); jr = std::max(jr, wid(z.jacRem[i][j])); }
          char b[96]; std::snprintf(b, sizeof b, " Dw %.4e jacRemw %.4e", dw, jr); return std::string(b); }); }
    } else if (mode == "cn") {
      capd::MpIMap f(mn_vf5, 5, 5, 5, order); mn_setpar(f); capd::MpICnOdeSolver solver(f, torder); solver.setAbsoluteTolerance(tol); solver.setRelativeTolerance(tol);
      capd::MpICnTimeMap tm(solver); tm.stopAfterStep(true); MpCnPped2Set s(c, B5, r0, rem, order);
      auto logCn = [&](const char* tag, double t, double hh) {   // CAPD keeps the C^n set's r, B private: hull, seed from mid(D), exc, jets
        IV v = (IV)s; IM D = (IM)s; std::printf("WRAPLOG %s step %ld t %.6f h %.4e ctr", tag, st, t, hh); for (int i = 0; i < 4; ++i) std::printf(" %.12e", midd(v[i]));
        double hull[4]; std::printf(" hull"); for (int i = 0; i < 4; ++i) { hull[i] = wid(v[i]); std::printf(" %.4e", hull[i]); }
        std::printf(" seed"); double sd[4]; for (int i = 0; i < 4; ++i) { double a = 0; for (int j = 0; j < 5; ++j) { double cij = 0; for (int k = 0; k < 5; ++k) cij += midd(D[i][k]) * midd(B5[k][j]); a += std::fabs(cij) * 2 * dU(r0[j].rightBound()); } sd[i] = a; std::printf(" %.4e", a); }
        std::printf(" exc"); for (int i = 0; i < 4; ++i) std::printf(" %.4e", hull[i] - sd[i]);
        const auto& J = s.currentSet();
        for (int k = 1; k <= order; ++k) { double mw = 0; capd::vectalg::Multipointer m = J.first(k); do { for (int i = 0; i < 4; ++i) mw = std::max(mw, wid(J(m)[i])); } while (J.hasNext(m)); std::printf(" J%dw %.4e", k, mw); }
        double lo, hi; t6range(v, lo, hi); std::printf(" t6 %.6e %.6e\n", lo, hi); std::fflush(stdout); };
      logCn("start", 0.0, 0.0);
      do { tm(Tstop, s); ++st; double tc = dU(tm.getCurrentTime().rightBound()); logCn("step", tc, tc - tp); tp = tc; } while (!tm.completed());
    } else throw std::runtime_error("mode must be c0|c1|cn");
    std::printf("WRAPEND steps %ld t %.6f wall %.1f s\nRESULT wrap %s DONE (diagnostic only)\n", st, tp, std::chrono::duration<double>(std::chrono::steady_clock::now() - T0).count(), mode.c_str());
    return 0;
  } catch (std::exception& e) {
    std::string m = e.what(); for (char& ch : m) if (ch == '\n') ch = ' ';
    std::printf("WRAPFAIL after step %ld t %.6f wall %.1f s\nRESULT wrap %s ERROR %s\n", st, tp, std::chrono::duration<double>(std::chrono::steady_clock::now() - T0).count(), mode.c_str(), m.substr(0, 400).c_str());
    return 4;
  }
}
