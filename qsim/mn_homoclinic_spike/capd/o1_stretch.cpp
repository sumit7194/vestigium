// O1 stretch diagnostic (O1_STRETCH_DIAG_PREREG.md, registered 1c19b73). FLOAT ONLY, not certified, no claims.
// Claude Opus 5.5 (Quantum), 2026-12-08. Field: qsim/capd/horseshoe/gen/mn_field.h (the file d0_main was built with).
// Build: clang++ -O2 -std=c++17 -I../../capd/horseshoe o1_stretch.cpp -o o1_stretch
// Usage: o1_stretch control | centre SPECTAG rtol | cloud SPECTAG   (SPECTAG = A or B2; constants below copy the specs)
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <random>
#include <string>
#include <vector>

struct D { double v; double d[5];
  D(double x = 0) : v(x) { for (double& q : d) q = 0; } };
inline D operator+(D a, const D& b) { a.v += b.v; for (int i = 0; i < 5; ++i) a.d[i] += b.d[i]; return a; }
inline D operator-(D a, const D& b) { a.v -= b.v; for (int i = 0; i < 5; ++i) a.d[i] -= b.d[i]; return a; }
inline D operator-(D a) { a.v = -a.v; for (double& q : a.d) q = -q; return a; }
inline D operator*(const D& a, const D& b) { D r(a.v * b.v); for (int i = 0; i < 5; ++i) r.d[i] = a.d[i] * b.v + a.v * b.d[i]; return r; }
inline D operator/(const D& a, const D& b) { D r(a.v / b.v); for (int i = 0; i < 5; ++i) r.d[i] = (a.d[i] * b.v - a.v * b.d[i]) / (b.v * b.v); return r; }
inline D sqrt(const D& a) { double s = std::sqrt(a.v); D r(s); for (int i = 0; i < 5; ++i) r.d[i] = a.d[i] / (2 * s); return r; }
inline D mn_exp(const D& a) { double e = std::exp(a.v); D r(e); for (int i = 0; i < 5; ++i) r.d[i] = a.d[i] * e; return r; }
inline double mn_exp(double a) { return std::exp(a); }
using std::sqrt;
#include "gen/mn_field.h"

static const double PK = 4, PAL = -1.0 / 3, PE = 0.93528150456799871854, PL = 12.972532035607280691;
static const double TSTOP = 375.63445076275184, GRID = 0.25;
static const double LAM0 = 26.86870318259847524640;

// spec constants (copied from capd/d0_specs/o1_A_w1e-2.spec and o1_B2_w1e-3.spec; r3 from the COVERAGE lines)
struct Spec { const char* tag; double w, bbar, ca[4], cb[4], r3[3]; };
static const Spec SPECS[2] = {
  {"A", 1e-2, 1.0 / 200, {3.1548990329323012, 1.2040006024531968, -0.6307102986061223, 0.7453932498517952},
   {0.358795768709061, -0.1979050398278323, 0.23001914864447565, -0.34430285558175777}, {1.6052e-05, 5.8940e-06, 5.0001e-03}},
  {"B2", 1e-3, 1.0 / 2000, {3.1494681904137551, 1.2097222777805805, -0.64077310747912153, 0.74539324985179523},
   {0.35969103065064401, -0.19999612856410917, 0.23466723719482938, -0.34430285558175777}, {1.6052e-07, 5.8940e-08, 5.0001e-04}}};

template <class S> static void field5(const S* z, S* f) {
  S c[5] = {S(PK), S(PAL), z[4], S(PE), S(PL)}; mn_field<S>(z, f, c); f[4] = S(0);
}
template <class S> static void lift(const S* u, S* z) {   // (a, b, beta) -> (x, y, px, py, beta), as d0_main's mn_lift5
  S c[5] = {S(PK), S(PAL), u[2], S(PE), S(PL)}; S xy[2] = {u[0], S(0)}, g[3]; mn_lift<S>(xy, g, c);
  z[0] = u[0]; z[1] = S(0); z[2] = u[1]; z[3] = sqrt((S(-1) - g[0] * u[1] * u[1] - S(2) * g[2]) / g[1]); z[4] = u[2];
}
static double t6of(const double* z) { return z[0] * z[0] - 1 + z[1] * z[1]; }
static void jac(const double* z, double J[5][5], double* f = nullptr) {
  D zd[5], fd[5]; for (int i = 0; i < 5; ++i) { zd[i] = D(z[i]); zd[i].d[i] = 1; }
  field5<D>(zd, fd); for (int i = 0; i < 5; ++i) { for (int j = 0; j < 5; ++j) J[i][j] = fd[i].d[j]; if (f) f[i] = fd[i].v; }
}
static void liftJ(const double* u, double* z, double Lj[5][3]) {
  D ud[3], zd[5]; for (int i = 0; i < 3; ++i) { ud[i] = D(u[i]); ud[i].d[i] = 1; }
  lift<D>(ud, zd); for (int i = 0; i < 5; ++i) { z[i] = zd[i].v; for (int j = 0; j < 3; ++j) Lj[i][j] = zd[i].d[j]; }
}

// ---- Dormand-Prince 5(4) on an augmented state: z (5) + W (5 x m, column-major), error control on z only
static const double C[7] = {0, 1. / 5, 3. / 10, 4. / 5, 8. / 9, 1, 1};
static const double A[7][6] = {{0}, {1. / 5}, {3. / 40, 9. / 40}, {44. / 45, -56. / 15, 32. / 9},
  {19372. / 6561, -25360. / 2187, 64448. / 6561, -212. / 729}, {9017. / 3168, -355. / 33, 46732. / 5247, 49. / 176, -5103. / 18656},
  {35. / 384, 0, 500. / 1113, 125. / 192, -2187. / 6784, 11. / 84}};
static const double B5[7] = {35. / 384, 0, 500. / 1113, 125. / 192, -2187. / 6784, 11. / 84, 0};
static const double B4[7] = {5179. / 57600, 0, 7571. / 16695, 393. / 640, -92097. / 339200, 187. / 2100, 1. / 40};
struct Sys { int m; };   // m tangent columns (0 = state only)
static void rhs(const Sys& s, const std::vector<double>& y, std::vector<double>& k) {
  k.assign(y.size(), 0.0);
  if (s.m == 0) { double f[5]; field5<double>(y.data(), f); for (int i = 0; i < 5; ++i) k[i] = f[i]; return; }
  double J[5][5], f[5]; jac(y.data(), J, f); for (int i = 0; i < 5; ++i) k[i] = f[i];
  for (int c = 0; c < s.m; ++c) for (int i = 0; i < 5; ++i) { double a = 0; for (int j = 0; j < 5; ++j) a += J[i][j] * y[5 + 5 * c + j]; k[5 + 5 * c + i] = a; }
}
// one trial step; returns the scaled error (<= 1 accept)
static double dpstep(const Sys& s, const std::vector<double>& y, double h, std::vector<double>& yn, double rtol) {
  int n = y.size(); std::vector<std::vector<double>> K(7); std::vector<double> yt(n);
  for (int st = 0; st < 7; ++st) { for (int i = 0; i < n; ++i) { double a = y[i]; for (int j = 0; j < st; ++j) a += h * A[st][j] * K[j][i]; yt[i] = a; } rhs(s, yt, K[st]); }
  yn.assign(n, 0); double err = 0;
  for (int i = 0; i < n; ++i) { double a5 = y[i], a4 = y[i]; for (int j = 0; j < 7; ++j) { a5 += h * B5[j] * K[j][i]; a4 += h * B4[j] * K[j][i]; } yn[i] = a5;
    if (i < 5) { double sc = rtol * (1 + std::max(std::fabs(y[i]), std::fabs(a5))); err = std::max(err, std::fabs(a5 - a4) / sc); } }
  for (double v : yn) if (!std::isfinite(v)) return INFINITY;
  return err;
}
// integrate to t1 (adaptive); h is carried; returns false on failure (t6 <= 0, non-finite, h < 1e-12)
static bool advance(const Sys& s, std::vector<double>& y, double& t, double t1, double& h, double rtol, std::string& why) {
  std::vector<double> yn;
  while (t < t1) {
    double hh = std::min(h, t1 - t); double e = dpstep(s, y, hh, yn, rtol);
    if (e <= 1) { t += hh; y = yn; if (!(t6of(y.data()) > 0)) { why = "t6<=0"; return false; } }
    double fac = (e == 0) ? 5 : std::min(5.0, std::max(0.2, 0.9 * std::pow(e, -0.2)));
    if (!std::isfinite(e)) fac = 0.2;
    h = hh * fac; if (h < 1e-12) { why = std::isfinite(e) ? "h<1e-12" : "nonfinite"; return false; }
  }
  return true;
}
// Modified Gram-Schmidt on m columns of W (5 x m in y[5..]); adds log norms to acc
static void qr(std::vector<double>& y, int m, double* acc) {
  for (int c = 0; c < m; ++c) { double* v = &y[5 + 5 * c];
    for (int p = 0; p < c; ++p) { double* q = &y[5 + 5 * p]; double d = 0; for (int i = 0; i < 5; ++i) d += v[i] * q[i]; for (int i = 0; i < 5; ++i) v[i] -= d * q[i]; }
    double nr = 0; for (int i = 0; i < 5; ++i) nr += v[i] * v[i]; nr = std::sqrt(nr); acc[c] += std::log(nr); for (int i = 0; i < 5; ++i) v[i] /= nr; }
}
static double d2norm(const double* z) {
  double J0[5][5], J1[5][5], best = 0, h = 1e-6; jac(z, J0);
  for (int k = 0; k < 5; ++k) { double zz[5]; std::memcpy(zz, z, sizeof zz); zz[k] += h; jac(zz, J1); double s = 0;
    for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) s += (J1[i][j] - J0[i][j]) * (J1[i][j] - J0[i][j]); best = std::max(best, std::sqrt(s) / h); }
  return best;
}
static const Spec& spec(const char* tag) { return std::strcmp(tag, "A") == 0 ? SPECS[0] : SPECS[1]; }

// ---- control: Kerr periodic orbit, one period, section map multiplier
static int control() {
  double u[3] = {2.75, 0, 0}, z[5], Lj[5][3]; liftJ(u, z, Lj);
  double f0[5]; field5<double>(z, f0); std::printf("CONTROL start z %.17g %.17g %.17g %.17g beta %g ; ydot %.6g\n", z[0], z[1], z[2], z[3], z[4], f0[1]);
  Sys s{5}; std::vector<double> y(30, 0.0); for (int i = 0; i < 5; ++i) { y[i] = z[i]; y[5 + 5 * i + i] = 1; }
  double t = 0, h = 1e-3, rtol = 1e-13; std::vector<double> yn, prev; double tprev; bool left = false;
  while (true) {
    prev = y; tprev = t; double e = dpstep(s, y, h, yn, rtol);
    if (e <= 1) { t += h; y = yn;
      if (y[1] < -1e-3) left = true;
      if (left && prev[1] < 0 && y[1] >= 0) break; }
    h *= (e == 0) ? 5 : std::min(5.0, std::max(0.2, 0.9 * std::pow(e, -0.2)));
    if (t > 1000) { std::printf("CONTROL no return before t 1000\n"); return 2; }
  }
  double lo = 0, hi = t - tprev;           // bisection on the step from prev to the crossing
  for (int it = 0; it < 200; ++it) { double mid = 0.5 * (lo + hi); dpstep(s, prev, mid, yn, rtol); if (yn[1] < 0) lo = mid; else hi = mid; if (hi - lo < 1e-15) break; }
  dpstep(s, prev, hi, yn, rtol); y = yn; t = tprev + hi;
  double f[5]; field5<double>(y.data(), f);
  double M[5][5]; for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) M[i][j] = y[5 + 5 * j + i];
  double Pm[5][5]; for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) Pm[i][j] = (i == j) - f[i] * (j == 1) / f[1];
  double DPf[5][2]; for (int i = 0; i < 5; ++i) for (int c = 0; c < 2; ++c) { double a = 0; for (int k = 0; k < 5; ++k) { double pm = 0; for (int j = 0; j < 5; ++j) pm += Pm[i][j] * M[j][k]; a += pm * Lj[k][c]; } DPf[i][c] = a; }
  double a = DPf[0][0], b = DPf[0][1], c = DPf[2][0], d = DPf[2][1];
  double tr = a + d, det = a * d - b * c, disc = tr * tr / 4 - det;
  double l1 = tr / 2 + std::sqrt(disc), l2 = tr / 2 - std::sqrt(disc);
  std::printf("CONTROL period %.12f return z %.3e %.3e %.3e ; DP [[%.12g %.12g] [%.12g %.12g]] det %.12g\n", t, y[0] - 2.75, y[1], y[2], a, b, c, d, det);
  double rel = std::fabs(l1 - LAM0) / LAM0, relP = std::fabs(l1 - LAM0 * (1 + 1e-6)) / (LAM0 * (1 + 1e-6));
  std::printf("CONTROL lambda_u %.15g lambda_s %.15g ; certified lambda0 %.15g ; rel %.3e\n", l1, l2, LAM0, rel);
  bool c1 = rel <= 1e-7, plant = relP <= 1e-7;
  // C2: QR log-stretch of DP^50 on the 2-D section map
  double Q[2][2] = {{1, 0}, {0, 1}}, acc[2] = {0, 0}; int N = 50;
  for (int n = 0; n < N; ++n) { double V[2][2]; for (int i = 0; i < 2; ++i) for (int j = 0; j < 2; ++j) { double m00[2][2] = {{a, b}, {c, d}}; V[i][j] = m00[i][0] * Q[0][j] + m00[i][1] * Q[1][j]; }
    double n0 = std::hypot(V[0][0], V[1][0]); double q0[2] = {V[0][0] / n0, V[1][0] / n0}; double dd = q0[0] * V[0][1] + q0[1] * V[1][1];
    double v1[2] = {V[0][1] - dd * q0[0], V[1][1] - dd * q0[1]}; double n1 = std::hypot(v1[0], v1[1]);
    acc[0] += std::log(n0); acc[1] += std::log(n1); Q[0][0] = q0[0]; Q[1][0] = q0[1]; Q[0][1] = v1[0] / n1; Q[1][1] = v1[1] / n1; }
  double c2v = acc[0] / N; bool c2 = std::fabs(c2v - std::log(LAM0)) <= 2e-2;
  // descriptive: single-period top stretch of the full flow tangent on the 2 section columns
  std::vector<double> yy(5 + 10); for (int i = 0; i < 5; ++i) yy[i] = y[i];
  for (int cc = 0; cc < 2; ++cc) for (int i = 0; i < 5; ++i) { double s_ = 0; for (int k = 0; k < 5; ++k) s_ += M[i][k] * Lj[k][cc]; yy[5 + 5 * cc + i] = s_; }
  double acc1[2] = {0, 0}; qr(yy, 2, acc1);
  std::printf("CONTROL C2 (1/50) log-stretch DP^50 %.9f vs ln lambda0 %.9f ; one-period flow top stretch %.6f (descriptive)\n", c2v, std::log(LAM0), acc1[0]);
  std::printf("CONTROL C1 %s ; C2 %s ; PLANT P %s\n", c1 ? "PASS" : "FAIL", c2 ? "PASS" : "FAIL", plant ? "PASSED (INVALID)" : "FAILED as required");
  bool ok = c1 && c2 && !plant; std::printf("CONTROL READING %s\n", ok ? "PASS" : "FAIL"); return ok ? 0 : 1;
}

static void centreU(const Spec& S, double* u) { u[0] = S.ca[0]; u[1] = S.cb[0]; u[2] = S.bbar; }

static int centre(const char* tag, double rtol) {
  const Spec& S = spec(tag); double u[3], z[5], Lj[5][3]; centreU(S, u); liftJ(u, z, Lj);
  Sys s{3}; std::vector<double> y(20); for (int i = 0; i < 5; ++i) y[i] = z[i];
  for (int c = 0; c < 3; ++c) for (int i = 0; i < 5; ++i) y[5 + 5 * c + i] = Lj[i][c];
  double acc[3] = {0, 0, 0}; qr(y, 3, acc); double base[3] = {acc[0], acc[1], acc[2]};   // stretch measured from the lifted unit columns
  for (int i = 0; i < 3; ++i) acc[i] = 0;
  std::printf("# centre %s rtol %g start x %.17g px %.17g py %.17g beta %.17g\n# t ls1 ls2 ls3 rate1 t6 d2f x y px py\n", tag, rtol, z[0], z[2], z[3], z[4]);
  double t = 0, h = 1e-3, prev1 = 0; std::vector<double> yn; std::string why;
  for (int g = 0; ; ++g) {
    double tg = std::min(g * GRID, TSTOP);
    if (g > 0) { // advance with QR after each accepted step
      while (t < tg) { double hh = std::min(h, tg - t); double e = dpstep(s, y, hh, yn, rtol);
        if (e <= 1) { t += hh; y = yn; qr(y, 3, acc); }
        h = hh * ((e == 0) ? 5 : std::min(5.0, std::max(0.2, 0.9 * std::pow(e, -0.2)))); if (h < 1e-12 || !std::isfinite(e)) { std::printf("# FAIL at t %.6f\n", t); return 1; } } }
    double rate = g > 0 ? (acc[0] - prev1) / (tg - (g - 1) * GRID) : 0; prev1 = acc[0];
    std::printf("%.4f %.9e %.9e %.9e %.6e %.9e %.4e %.12e %.12e %.12e %.12e\n", tg, acc[0], acc[1], acc[2], rate, t6of(y.data()), d2norm(y.data()), y[0], y[1], y[2], y[3]);
    if (tg >= TSTOP) break;
  }
  return 0;
}

static int cloud(const char* tag) {
  const Spec& S = spec(tag); std::vector<std::array<double, 3>> pts; (void)pts;
  std::vector<double> U;   // flattened (a, b, beta)
  std::mt19937_64 rng(20261208); std::uniform_real_distribution<double> uni(-1, 1);
  auto add = [&](double za, double zb, double zbeta) {   // u = u0 + C3 z
    U.push_back(S.ca[0] + za + S.ca[1] * zbeta); U.push_back(S.cb[0] + zb + S.cb[1] * zbeta); U.push_back(S.bbar + zbeta); };
  for (int i = 0; i < 512; ++i) add(S.r3[0] * uni(rng), S.r3[1] * uni(rng), S.r3[2] * uni(rng));
  for (int c = 0; c < 8; ++c) add(S.r3[0] * ((c & 1) ? 1 : -1), S.r3[1] * ((c & 2) ? 1 : -1), S.r3[2] * ((c & 4) ? 1 : -1));
  int ncl = U.size() / 3;
  for (int k = 0; k <= 100; ++k) { double sv = -1 + 0.02 * k, hw = S.w / 2 * sv, ya = 0, yb = 0, p = 1;
    for (int j = 1; j <= 3; ++j) { p *= hw; ya += S.ca[j] * p; yb += S.cb[j] * p; }
    U.push_back(S.ca[0] + ya); U.push_back(S.cb[0] + yb); U.push_back(S.bbar + hw); }
  int n = U.size() / 3, ng = (int)std::ceil(TSTOP / GRID) + 1;
  // centre orbit on the grid (state only, rtol 1e-12)
  std::vector<std::vector<double>> cz(ng); { double u[3], z[5], Lj[5][3]; centreU(S, u); liftJ(u, z, Lj); Sys s0{0}; std::vector<double> y(z, z + 5); double t = 0, h = 1e-3; std::string why;
    for (int g = 0; g < ng; ++g) { double tg = std::min(g * GRID, TSTOP); if (g) advance(s0, y, t, tg, h, 1e-12, why); cz[g] = y; } }
  std::vector<double> spread(ng, 0), mint6(ng, INFINITY); std::vector<int> alive(ng, 0); std::vector<double> mint6cl(ng, INFINITY);
  int nfail = 0; double minAll = INFINITY, tMin = -1; int whoMin = -1;
  for (int p = 0; p < n; ++p) { double u[3] = {U[3 * p], U[3 * p + 1], U[3 * p + 2]}, z[5]; lift<double>(u, z);
    Sys s0{0}; std::vector<double> y(z, z + 5); double t = 0, h = 1e-3; std::string why; bool ok = true;
    for (int g = 0; g < ng && ok; ++g) { double tg = std::min(g * GRID, TSTOP); if (g) ok = advance(s0, y, t, tg, h, 1e-12, why);
      if (!ok) { ++nfail; std::printf("FAIL point %d (%s) at t %.6f reason %s t6 %.3e x %.6g y %.6g\n", p, p < ncl ? "cloud" : "curve", t, why.c_str(), t6of(y.data()), y[0], y[1]); break; }
      double dd = 0; for (int i = 0; i < 4; ++i) dd = std::max(dd, std::fabs(y[i] - cz[g][i])); double tt = t6of(y.data());
      spread[g] = std::max(spread[g], dd); mint6[g] = std::min(mint6[g], tt); alive[g]++; if (tt < minAll) { minAll = tt; tMin = tg; whoMin = p; } } }
  std::printf("# cloud %s : %d points (%d cloud incl. 8 corners, %d curve), %d failed ; min t6 over all true points %.6e at t %.4f (point %d)\n", tag, n, ncl, n - ncl, nfail, minAll, tMin, whoMin);
  std::printf("# t spread mint6 alive centre_t6\n");
  for (int g = 0; g < ng; ++g) std::printf("%.4f %.6e %.9e %d %.9e\n", std::min(g * GRID, TSTOP), spread[g], mint6[g], alive[g], t6of(cz[g].data()));
  return 0;
}

// amendment 1 C (O1_WRAP_LOG_PREREG.md, 562bdf5): the same 520 cloud points (512 random + 8 corners, same seed), every
// point's 4-D state at the given times, with its box offset z (u = u0 + C3 z). One line per point and time.
static int snap(const char* tag, int nt, char** ts) {
  const Spec& S = spec(tag); std::vector<double> T; for (int i = 0; i < nt; ++i) T.push_back(std::atof(ts[i])); std::sort(T.begin(), T.end());
  std::mt19937_64 rng(20261208); std::uniform_real_distribution<double> uni(-1, 1); std::vector<std::array<double, 3>> Z;
  for (int i = 0; i < 512; ++i) { double a = S.r3[0] * uni(rng), b = S.r3[1] * uni(rng), c = S.r3[2] * uni(rng); Z.push_back({a, b, c}); }
  for (int c = 0; c < 8; ++c) Z.push_back({S.r3[0] * ((c & 1) ? 1 : -1), S.r3[1] * ((c & 2) ? 1 : -1), S.r3[2] * ((c & 4) ? 1 : -1)});
  std::printf("# snap %s : z0 z1 z2 then t x y px py, per point and time\n", tag);
  for (size_t p = 0; p < Z.size(); ++p) { double u[3] = {S.ca[0] + Z[p][0] + S.ca[1] * Z[p][2], S.cb[0] + Z[p][1] + S.cb[1] * Z[p][2], S.bbar + Z[p][2]}, z[5]; lift<double>(u, z);
    Sys s0{0}; std::vector<double> y(z, z + 5); double t = 0, h = 1e-3; std::string why;
    for (double tg : T) { if (!advance(s0, y, t, tg, h, 1e-12, why)) { std::printf("FAIL point %zu at t %.6f %s\n", p, t, why.c_str()); break; }
      std::printf("%zu %.17e %.17e %.17e %.6f %.17e %.17e %.17e %.17e\n", p, Z[p][0], Z[p][1], Z[p][2], tg, y[0], y[1], y[2], y[3]); } }
  return 0;
}

// O1_SPLIT_LADDER_PREREG.md (363ab85): the true cloud of piece J of K along z_2: 256 random points and the 8 corners of
// the piece, to T_stop; on the 0.25 grid, the max distance from the piece's centre orbit (4-D state) and the alive count.
static int cloudp(const char* tag, int K, int J) {
  const Spec& S = spec(tag); double r2 = S.r3[2] / K, zc = -S.r3[2] + (2 * J + 1) * r2;
  std::mt19937_64 rng(20261208 + 1000 * K + J); std::uniform_real_distribution<double> uni(-1, 1); std::vector<std::array<double, 3>> Z;
  for (int i = 0; i < 256; ++i) { double a = S.r3[0] * uni(rng), b = S.r3[1] * uni(rng), c = zc + r2 * uni(rng); Z.push_back({a, b, c}); }
  for (int c = 0; c < 8; ++c) Z.push_back({S.r3[0] * ((c & 1) ? 1 : -1), S.r3[1] * ((c & 2) ? 1 : -1), zc + r2 * ((c & 4) ? 1 : -1)});
  int ng = (int)std::ceil(TSTOP / GRID) + 1;
  auto toU = [&](const std::array<double, 3>& z, double* u) { u[0] = S.ca[0] + z[0] + S.ca[1] * z[2]; u[1] = S.cb[0] + z[1] + S.cb[1] * z[2]; u[2] = S.bbar + z[2]; };
  std::vector<std::vector<double>> cz(ng); { double u[3], z[5]; toU({0, 0, zc}, u); lift<double>(u, z); Sys s0{0}; std::vector<double> y(z, z + 5); double t = 0, h = 1e-3; std::string why;
    for (int g = 0; g < ng; ++g) { double tg = std::min(g * GRID, TSTOP); if (g) advance(s0, y, t, tg, h, 1e-12, why); cz[g] = y; } }
  std::vector<double> spread(ng, 0); std::vector<int> alive(ng, 0); int nfail = 0;
  for (auto& zz : Z) { double u[3], z[5]; toU(zz, u); lift<double>(u, z); Sys s0{0}; std::vector<double> y(z, z + 5); double t = 0, h = 1e-3; std::string why; bool ok = true;
    for (int g = 0; g < ng && ok; ++g) { double tg = std::min(g * GRID, TSTOP); if (g) ok = advance(s0, y, t, tg, h, 1e-12, why); if (!ok) { ++nfail; break; }
      double dd = 0; for (int i = 0; i < 4; ++i) dd = std::max(dd, std::fabs(y[i] - cz[g][i])); spread[g] = std::max(spread[g], dd); alive[g]++; } }
  std::printf("# cloudp %s K %d J %d zc %.17e r2 %.17e : %zu points, %d failed\n# t spread alive\n", tag, K, J, zc, r2, Z.size(), nfail);
  for (int g = 0; g < ng; ++g) std::printf("%.4f %.6e %d\n", std::min(g * GRID, TSTOP), spread[g], alive[g]);
  return 0;
}

int main(int argc, char** argv) {
  if (argc >= 4 && std::string(argv[1]) == "snap") return snap(argv[2], argc - 3, argv + 3);
  if (argc == 5 && std::string(argv[1]) == "cloudp") return cloudp(argv[2], std::atoi(argv[3]), std::atoi(argv[4]));
  if (argc < 2) { std::fprintf(stderr, "usage: o1_stretch control | centre A|B2 rtol | cloud A|B2\n"); return 2; }
  std::string m = argv[1];
  if (m == "control") return control();
  if (m == "centre" && argc == 4) return centre(argv[2], std::atof(argv[3]));
  if (m == "cloud" && argc == 3) return cloud(argv[2]);
  std::fprintf(stderr, "bad args\n"); return 2;
}
