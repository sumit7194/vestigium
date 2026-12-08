// O1 wrap log, DOUBLE intervals (O1_WRAP_LOG_PREREG.md amendment 1, 562bdf5). DIAGNOSTIC ONLY, not proof code (built
// without the MPFR guard): wrap_main.cpp's start set and WRAPLOG line with CAPD's double-interval types, and a choice of
// set representation. Spec decimals are read as doubles (start offset ~1e-16). Claude Opus 5.5 (Quantum), 2026-12-08.
// Usage: wrap_dbl SETTYPE SPEC [order]
//   SETTYPE: c0pped2 | c0rect2 | c0trip | c1pped2 | cnpped2 (O1's policy) | cnrect2      (cn order default 2)
// No watchdog, no caps.
#include "capd/capdlib.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>
#include "capd/dynset/CnRect2Set.hpp"
using capd::interval; using capd::autodiff::Node; typedef capd::IVector IV; typedef capd::IMatrix IM;
typedef capd::dynset::CnRect2Set<IM, capd::dynset::FactorReorganization<capd::dynset::InverseQRPolicy<>>> CnPped2Set;

static interval Q(const std::string& s) { size_t k = s.find('/'); if (k == std::string::npos) return interval(std::strtod(s.c_str(), nullptr));
  return interval(std::strtod(s.substr(0, k).c_str(), nullptr)) / interval(std::strtod(s.substr(k + 1).c_str(), nullptr)); }
static double wid(const interval& x) { return x.rightBound() - x.leftBound(); }
static double amag(const interval& x) { return std::max(std::fabs(x.leftBound()), std::fabs(x.rightBound())); }
static double midd(const interval& x) { return 0.5 * (x.leftBound() + x.rightBound()); }
static interval sym(const interval& r) { return interval(-r.rightBound(), r.rightBound()); }
struct Spec { std::map<std::string, std::vector<std::string>> kv;
  Spec(const char* fn) { std::ifstream in(fn); if (!in) throw std::runtime_error("cannot open spec"); std::string ln;
    while (std::getline(in, ln)) { std::istringstream is(ln); std::string k, v; if (!(is >> k) || k[0] == '#') continue; while (is >> v) kv[k].push_back(v); } }
  const std::vector<std::string>& v(const std::string& k) const { auto it = kv.find(k); if (it == kv.end()) throw std::runtime_error("spec key missing: " + k); return it->second; }
  interval q(const std::string& k, size_t i = 0) const { return Q(v(k).at(i)); }
  int i(const std::string& k) const { return std::stoi(v(k).at(0)); }
  double d(const std::string& k) const { return std::stod(v(k).at(0)); }
};
inline Node mn_exp(const Node& a) { return exp(a); }
inline interval mn_exp(const interval& a) { return exp(a); }
#include "gen/mn_field.h"
void mn_vf5(Node, Node in[], int, Node o[], int, Node par[], int) { Node c[5] = {par[0], par[1], in[4], par[2], par[3]}; mn_field<Node>(in, o, c); o[4] = par[4]; }
void mn_lift5(Node, Node in[], int, Node o[], int, Node par[], int) {
  Node c[5] = {par[0], par[1], in[2], par[2], par[3]}; Node xy[2] = {in[0], par[4]}, g[3]; mn_lift<Node>(xy, g, c);
  o[0] = in[0]; o[1] = par[4]; o[2] = in[1]; o[3] = sqrt((-1 - g[0] * in[1] * in[1] - 2 * g[2]) / g[1]); o[4] = in[2];
}
static void mn_setpar(capd::IMap& f) { f.setParameter(0, interval(4)); f.setParameter(1, interval(-1) / interval(3)); f.setParameter(2, Q("0.93528150456799871854"));
  f.setParameter(3, Q("12.972532035607280691")); f.setParameter(4, interval(0)); }

static void svd(std::vector<std::vector<double>> A, double& smax, double& smin) {   // one-sided Jacobi, descriptive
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
  std::vector<std::vector<double>> A(rows, std::vector<double>(cols.size())); for (int i = 0; i < rows; ++i) for (size_t j = 0; j < cols.size(); ++j) A[i][j] = midd(M[i][cols[j]]); return A; }

template <class SetT> static void logC0(const char* tag, long st, double t, double h, const SetT& s, const std::string& extra) {
  constexpr bool trip = std::is_same<SetT, capd::C0TripletonSet>::value;
  IV v = (IV)s; IV x = s.get_x(); IM C = s.get_C(); IV r0 = s.get_r0();
  std::printf("WRAPLOG %s step %ld t %.6f h %.4e ctr", tag, st, t, h); for (int i = 0; i < 4; ++i) std::printf(" %.12e", midd(x[i]));
  double hull[4], sd[4]; std::printf(" hull"); for (int i = 0; i < 4; ++i) { hull[i] = wid(v[i]); std::printf(" %.4e", hull[i]); }
  std::printf(" seed"); for (int i = 0; i < 4; ++i) { double a = 0; for (int j = 0; j < 5; ++j) a += std::fabs(midd(C[i][j])) * 2 * r0[j].rightBound(); sd[i] = a; std::printf(" %.4e", a); }
  double cmx, cmn; svd(midm(C, 5, {0, 1, 2}), cmx, cmn);
  if constexpr (trip) { std::printf(" dirt"); for (int i = 0; i < 4; ++i) std::printf(" %.4e", hull[i] - sd[i]); std::printf(" rmax nan Csv %.4e %.4e Ccond %.4e Bsv nan nan Bcond nan", cmx, cmn, cmx / cmn); }
  else { IM B = s.get_B(); IV r = s.get_r(); IV Br = B * r; std::printf(" dirt"); for (int i = 0; i < 4; ++i) std::printf(" %.4e", wid(Br[i]));
    double rmax = 0; for (int i = 0; i < 5; ++i) rmax = std::max(rmax, amag(r[i])); double bmx, bmn; svd(midm(B, 5, {0, 1, 2, 3, 4}), bmx, bmn);
    std::printf(" rmax %.4e Csv %.4e %.4e Ccond %.4e Bsv %.4e %.4e Bcond %.4e", rmax, cmx, cmn, cmx / cmn, bmx, bmn, bmx / bmn); }
  double rw = 0, jw = 0; for (int i = 0; i < 5; ++i) { rw = std::max(rw, wid(s.rem[i])); for (int j = 0; j < 5; ++j) jw = std::max(jw, wid(s.jacPhi[i][j])); }
  interval t6 = v[0] * v[0] - interval(1) + v[1] * v[1];
  std::printf(" remw %.4e jacw %.4e t6 %.6e %.6e%s\n", rw, jw, t6.leftBound(), t6.rightBound(), extra.c_str()); std::fflush(stdout);
}

int main(int argc, char** argv) {
  if (argc < 3) { std::fprintf(stderr, "usage: wrap_dbl SETTYPE SPEC [order]\n"); return 2; }
  std::string mode = argv[1]; int order = argc > 3 ? std::atoi(argv[3]) : 2;
  int splitK = 1, splitJ = -1; if (argc > 6 && std::string(argv[4]) == "split") { splitK = std::atoi(argv[5]); splitJ = std::atoi(argv[6]); }
  auto T0 = std::chrono::steady_clock::now(); long st = 0; double tp = 0;
  try {
    Spec S(argv[2]); interval Tstop = S.q("Tstop"); int torder = S.i("torder"); double tol = S.d("tol");
    std::printf("RUN wrap_dbl %s spec %s order %d torder %d tol %.1e double\n", mode.c_str(), argv[2], order, torder, tol); std::fflush(stdout);
    interval w = S.q("w"), bbar = S.q("bbar"), h = w / interval(2), rball = S.q("rball"); int qc = S.i("qcentre");
    std::vector<interval> yv[2]; for (int j = 0; j < 2; ++j) { yv[j].assign(qc + 1, interval(0)); interval hk(1);
      for (int k = 1; k <= qc; ++k) { hk = hk * h; yv[j][k] = S.q(j == 0 ? "ca" : "cb", k) * hk; } }
    IV u0(3); u0[0] = S.q("ca", 0); u0[1] = S.q("cb", 0); u0[2] = bbar;
    IM C3(3, 3); C3[0][0] = C3[1][1] = C3[2][2] = interval(1); C3[0][2] = S.q("ca", 1); C3[1][2] = S.q("cb", 1);
    std::vector<interval> tp_[2]; for (int j = 0; j < 2; ++j) { tp_[j] = yv[j]; tp_[j][1] = tp_[j][1] - C3[j][2] * h; }
    int nsub = S.i("nsub"); double tb[2] = {0, 0};
    for (int k = 0; k < nsub; ++k) { interval sk(-1 + 2.0 * k / nsub, -1 + 2.0 * (k + 1) / nsub);
      for (int j = 0; j < 2; ++j) { interval r_(0); for (size_t q = tp_[j].size(); q-- > 0;) r_ = r_ * sk + tp_[j][q]; tb[j] = std::max(tb[j], amag(r_)); } }
    IV r3(3); interval marg(1.000001); r3[0] = (interval(tb[0]) + rball) * marg; r3[1] = (interval(tb[1]) + rball) * marg; r3[2] = h * marg;
    std::printf("R3 %.4e %.4e %.4e\n", r3[0].rightBound(), r3[1].rightBound(), r3[2].rightBound());
    capd::IMap L(mn_lift5, 5, 5, 5, 1); mn_setpar(L);
    IV rt(3); for (int i = 0; i < 3; ++i) rt[i] = sym(r3[i]);
    if (splitK > 1 || splitJ >= 0) {   // O1_SPLIT_LADDER_PREREG.md (363ab85): piece J of K along z_2 (beta); centre moved, radius r3_2/K (1 + 1e-12)
      if (splitJ < 0 || splitJ >= splitK) throw std::runtime_error("split J out of range");
      interval r2 = r3[2] / interval(splitK) * interval(1 + 1e-12), zc = -r3[2] + interval(2 * splitJ + 1) * r3[2] / interval(splitK);
      IV dz(3); dz[0] = dz[1] = interval(0); dz[2] = zc; IV du = C3 * dz; for (int i = 0; i < 3; ++i) u0[i] = u0[i] + du[i];   // kept as an interval: the lift of the interval centre covers it
      interval zlo = zc - r2, zhi = zc + r2; rt[2] = sym(r2);
      std::printf("PIECE K %d J %d z2 %.17e %.17e (outward) r3_2 %.17e zc %.17e\n", splitK, splitJ, zlo.leftBound(), zhi.rightBound(), r3[2].rightBound(), midd(zc));
    }
    IV U3 = u0 + C3 * rt; IV U(5), um5(5); for (int i = 0; i < 3; ++i) { U[i] = U3[i]; um5[i] = u0[i]; } U[3] = U[4] = um5[3] = um5[4] = interval(0);
    IM DLm(5, 5); IV xm = L(um5, DLm); IM DLU(5, 5); L(U, DLU);
    IM C5(5, 5); for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) C5[i][j] = C3[i][j];
    IM Bm = DLm * C5; IM B5(5, 5); for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) B5[i][j] = interval(midd(Bm[i][j]));
    IV c(5); for (int i = 0; i < 5; ++i) c[i] = interval(midd(xm[i]));
    IV r0(5); for (int i = 0; i < 3; ++i) r0[i] = rt[i]; r0[3] = r0[4] = interval(0);
    IV rem = (xm - c) + (DLU * C5 - B5) * r0;
    if (mode.rfind("c0", 0) == 0 || mode == "c1pped2") {
      capd::IMap f(mn_vf5, 5, 5, 5, 1); mn_setpar(f); capd::IOdeSolver solver(f, torder); solver.setAbsoluteTolerance(tol); solver.setRelativeTolerance(tol);
      capd::ITimeMap tm(solver); tm.stopAfterStep(true);
      auto run = [&](auto& s, auto extra) { logC0("start", 0, 0.0, 0.0, s, extra(s));
        do { tm(Tstop, s); ++st; double tc = tm.getCurrentTime().rightBound(); logC0("step", st, tc, tc - tp, s, extra(s)); tp = tc; } while (!tm.completed()); };
      auto none = [](const auto&) { return std::string(); };
      if (mode == "c0pped2") { capd::C0Pped2Set s(c, B5, r0, rem); run(s, none); }
      else if (mode == "c0rect2") { capd::C0Rect2Set s(c, B5, r0, rem); run(s, none); }
      else if (mode == "c0trip") { capd::C0TripletonSet s(c, B5, r0, rem); run(s, none); }
      else if (mode == "c1pped2") { capd::C1Pped2Set s(c, B5, r0, rem);
        run(s, [](const capd::C1Pped2Set& z) { IM D = (IM)z; double dw = 0, jr = 0; for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) { dw = std::max(dw, wid(D[i][j])); jr = std::max(jr, wid(z.jacRem[i][j])); }
          char b[96]; std::snprintf(b, sizeof b, " Dw %.4e jacRemw %.4e", dw, jr); return std::string(b); }); }
      else throw std::runtime_error("unknown set type");
    } else if (mode == "cnpped2" || mode == "cnrect2") {
      capd::IMap f(mn_vf5, 5, 5, 5, order); mn_setpar(f); capd::ICnOdeSolver solver(f, torder); solver.setAbsoluteTolerance(tol); solver.setRelativeTolerance(tol);
      capd::ICnTimeMap tm(solver); tm.stopAfterStep(true);
      auto runn = [&](auto& s) {
        auto logCn = [&](const char* tag, double t, double hh) { IV v = (IV)s; IM D = (IM)s;
          std::printf("WRAPLOG %s step %ld t %.6f h %.4e ctr", tag, st, t, hh); for (int i = 0; i < 4; ++i) std::printf(" %.12e", midd(v[i]));
          double hull[4], sd[4]; std::printf(" hull"); for (int i = 0; i < 4; ++i) { hull[i] = wid(v[i]); std::printf(" %.4e", hull[i]); }
          std::printf(" seed"); for (int i = 0; i < 4; ++i) { double a = 0; for (int j = 0; j < 5; ++j) { double cij = 0; for (int k = 0; k < 5; ++k) cij += midd(D[i][k]) * midd(B5[k][j]); a += std::fabs(cij) * 2 * r0[j].rightBound(); } sd[i] = a; std::printf(" %.4e", a); }
          std::printf(" exc"); for (int i = 0; i < 4; ++i) std::printf(" %.4e", hull[i] - sd[i]);
          const auto& J = s.currentSet();
          for (int k = 1; k <= order; ++k) { double mw = 0; capd::vectalg::Multipointer m = J.first(k); do { for (int i = 0; i < 4; ++i) mw = std::max(mw, wid(J(m)[i])); } while (J.hasNext(m)); std::printf(" J%dw %.4e", k, mw); }
          interval t6 = v[0] * v[0] - interval(1) + v[1] * v[1]; std::printf(" t6 %.6e %.6e\n", t6.leftBound(), t6.rightBound()); std::fflush(stdout); };
        logCn("start", 0.0, 0.0);
        do { tm(Tstop, s); ++st; double tc = tm.getCurrentTime().rightBound(); logCn("step", tc, tc - tp); tp = tc; } while (!tm.completed()); };
      if (mode == "cnpped2") { CnPped2Set s(c, B5, r0, rem, order); runn(s); } else { capd::CnRect2Set s(c, B5, r0, rem, order); runn(s); }
    } else throw std::runtime_error("unknown set type");
    std::printf("WRAPEND steps %ld t %.6f wall %.1f s\nRESULT wrap_dbl %s DONE (diagnostic only)\n", st, tp, std::chrono::duration<double>(std::chrono::steady_clock::now() - T0).count(), mode.c_str());
    return 0;
  } catch (std::exception& e) {
    std::string m = e.what(); for (char& ch : m) if (ch == '\n') ch = ' ';
    std::printf("WRAPFAIL after step %ld t %.6f wall %.1f s\nRESULT wrap_dbl %s ERROR %s\n", st, tp, std::chrono::duration<double>(std::chrono::steady_clock::now() - T0).count(), mode.c_str(), m.substr(0, 400).c_str());
    return 4;
  }
}
