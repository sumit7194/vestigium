// The wall, three levers on the real orbit (TM_WALL_DEMO_PREREG.md, registered 14be6fd). FLOAT PROTOTYPE, NOT RIGOROUS:
// double arithmetic with no outward rounding, estimated Taylor tails, RK4 with its own error not enclosed, and an
// estimated leftover-coupling term. A demonstration of the structure, not a CAPD replacement and not a proof.
// Claude Opus 5.5 (Quantum), 2026-12-09. Field: qsim/capd/horseshoe/gen/mn_field.h (blob 152c0d4).
// Build: clang++ -O2 -std=c++17 -I../../capd/horseshoe tm_wall.cpp -o tm_wall
// Usage: tm_wall N K J [frameoff]     (degree N in s, piece J of K along beta of O1's Stage A box)
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

// ---------------- intervals (plain double; NOT outward-rounded)
struct Iv { double lo, hi; Iv(double a = 0) : lo(a), hi(a) {} Iv(double a, double b) : lo(a), hi(b) {} };
inline Iv operator+(Iv a, Iv b) { return {a.lo + b.lo, a.hi + b.hi}; }
inline Iv operator-(Iv a, Iv b) { return {a.lo - b.hi, a.hi - b.lo}; }
inline Iv operator*(Iv a, Iv b) { double p[4] = {a.lo * b.lo, a.lo * b.hi, a.hi * b.lo, a.hi * b.hi}; return {*std::min_element(p, p + 4), *std::max_element(p, p + 4)}; }
inline double mag(Iv a) { return std::max(std::fabs(a.lo), std::fabs(a.hi)); }

// ---------------- 1-D Taylor model in s in [-1, 1]: degree <= NDEG coefficients + an interval remainder
constexpr int NMAX = 8; static int NDEG = 6;
struct TM { double c[NMAX + 1]; Iv r;
  TM(double a = 0) : r(0) { std::memset(c, 0, sizeof c); c[0] = a; } };
static double csum(const TM& a) { double s = 0; for (int k = 1; k <= NDEG; ++k) s += std::fabs(a.c[k]); return s; }
static Iv range(const TM& a) { double s = csum(a); return Iv(a.c[0] - s, a.c[0] + s) + a.r; }   // coefficient-sum bound
inline TM operator+(const TM& a, const TM& b) { TM o; for (int k = 0; k <= NDEG; ++k) o.c[k] = a.c[k] + b.c[k]; o.r = a.r + b.r; return o; }
inline TM operator-(const TM& a, const TM& b) { TM o; for (int k = 0; k <= NDEG; ++k) o.c[k] = a.c[k] - b.c[k]; o.r = a.r - b.r; return o; }
inline TM operator-(const TM& a) { TM o; for (int k = 0; k <= NDEG; ++k) o.c[k] = -a.c[k]; o.r = Iv(-a.r.hi, -a.r.lo); return o; }
inline TM operator*(const TM& a, const TM& b) {
  TM o; double drop = 0;
  for (int i = 0; i <= NDEG; ++i) { if (a.c[i] == 0) continue; for (int j = 0; j <= NDEG; ++j) { double p = a.c[i] * b.c[j]; if (i + j <= NDEG) o.c[i + j] += p; else drop += std::fabs(p); } }
  Iv pa(a.c[0] - csum(a), a.c[0] + csum(a)), pb(b.c[0] - csum(b), b.c[0] + csum(b));
  o.r = pa * b.r + pb * a.r + a.r * b.r + Iv(-drop, drop); return o; }
// f(a) by its Taylor series about a's constant term; g(x0, k) = f^(k)(x0)/k!; tail estimated (NOT rigorous)
template <class G> static TM compose(const TM& a, G g, bool positive, const char* name) {
  double c0 = a.c[0]; TM t = a; t.c[0] = 0; Iv rt = range(t); if (positive && !(c0 + rt.lo > 0)) throw std::runtime_error(std::string(name) + " of a nonpositive range");
  TM o(g(c0, NDEG)); for (int k = NDEG - 1; k >= 0; --k) o = o * t + TM(g(c0, k));
  double B = mag(rt), tl = 0; for (double x : {c0 + rt.lo, c0, c0 + rt.hi}) tl = std::max(tl, std::fabs(g(x, NDEG + 1)));
  tl *= std::pow(B, NDEG + 1); o.r = o.r + Iv(-tl, tl); return o; }
static double gsqrt(double x, int k) { double b = 1; for (int i = 0; i < k; ++i) b *= (0.5 - i) / (i + 1); return b * std::pow(x, 0.5 - k); }
static double gexp(double x, int k) { double f = 1; for (int i = 2; i <= k; ++i) f *= i; return std::exp(x) / f; }
static double grec(double x, int k) { return ((k & 1) ? -1.0 : 1.0) * std::pow(x, -k - 1); }
inline TM sqrt(const TM& a) { return compose(a, gsqrt, true, "sqrt"); }
inline TM mn_exp(const TM& a) { return compose(a, gexp, false, "exp"); }
inline TM operator/(const TM& a, const TM& b) { if (b.c[0] < 0) return -(a / (-b)); return a * compose(b, grec, true, "1/x"); }
inline double mn_exp(double a) { return std::exp(a); }
using std::sqrt;

// ---------------- dual numbers over T (5 tangents), for the field's Jacobian
template <class T> struct Du { T v; T d[5]; Du() : v(0) { for (auto& q : d) q = T(0); } Du(const T& a) : v(a) { for (auto& q : d) q = T(0); } };
template <class T> inline Du<T> operator+(const Du<T>& a, const Du<T>& b) { Du<T> o(a.v + b.v); for (int i = 0; i < 5; ++i) o.d[i] = a.d[i] + b.d[i]; return o; }
template <class T> inline Du<T> operator-(const Du<T>& a, const Du<T>& b) { Du<T> o(a.v - b.v); for (int i = 0; i < 5; ++i) o.d[i] = a.d[i] - b.d[i]; return o; }
template <class T> inline Du<T> operator-(const Du<T>& a) { Du<T> o(-a.v); for (int i = 0; i < 5; ++i) o.d[i] = -a.d[i]; return o; }
template <class T> inline Du<T> operator*(const Du<T>& a, const Du<T>& b) { Du<T> o(a.v * b.v); for (int i = 0; i < 5; ++i) o.d[i] = a.d[i] * b.v + a.v * b.d[i]; return o; }
template <class T> inline Du<T> operator/(const Du<T>& a, const Du<T>& b) { T iv = T(1) / b.v; Du<T> o(a.v * iv); for (int i = 0; i < 5; ++i) o.d[i] = (a.d[i] - o.v * b.d[i]) * iv; return o; }
template <class T> inline Du<T> sqrt(const Du<T>& a) { using std::sqrt; T s = sqrt(a.v); T h = T(1) / (T(2) * s); Du<T> o(s); for (int i = 0; i < 5; ++i) o.d[i] = a.d[i] * h; return o; }
template <class T> inline Du<T> mn_exp(const Du<T>& a) { T e = mn_exp(a.v); Du<T> o(e); for (int i = 0; i < 5; ++i) o.d[i] = a.d[i] * e; return o; }
#include "gen/mn_field.h"

static const double PK = 4, PAL = -1.0 / 3, PE = 0.93528150456799871854, PL = 12.972532035607280691;
static double TSTOP = 375.63445076275184;   /* T-tests: 'leg' overrides */
// O1 Stage A spec (o1_A_w1e-2.spec) and its r3 (COVERAGE line)
static double CA[2] = {3.1548990329323012, 1.2040006024531968}, CB[2] = {0.358795768709061, -0.1979050398278323}, BBAR = 1.0 / 200;
static double R3[3] = {1.5861e-05, 5.7938e-06, 5.0000e-03};

template <class S> static void field5(const S* z, S* f) { S c[5] = {S(PK), S(PAL), z[4], S(PE), S(PL)}; mn_field<S>(z, f, c); f[4] = S(0); }
template <class S> static void lift(const S* u, S* z) {
  S c[5] = {S(PK), S(PAL), u[2], S(PE), S(PL)}; S xy[2] = {u[0], S(0)}, g[3]; mn_lift<S>(xy, g, c);
  z[0] = u[0]; z[1] = S(0); z[2] = u[1]; z[3] = sqrt((S(-1) - g[0] * u[1] * u[1] - S(2) * g[2]) / g[1]); z[4] = u[2]; }

// ---------------- float truth (DP5 adaptive, rtol 1e-12), as o1_stretch.cpp
static const double CC[7] = {0, 1. / 5, 3. / 10, 4. / 5, 8. / 9, 1, 1};
static const double AA[7][6] = {{0}, {1. / 5}, {3. / 40, 9. / 40}, {44. / 45, -56. / 15, 32. / 9}, {19372. / 6561, -25360. / 2187, 64448. / 6561, -212. / 729},
  {9017. / 3168, -355. / 33, 46732. / 5247, 49. / 176, -5103. / 18656}, {35. / 384, 0, 500. / 1113, 125. / 192, -2187. / 6784, 11. / 84}};
static const double B5[7] = {35. / 384, 0, 500. / 1113, 125. / 192, -2187. / 6784, 11. / 84, 0}, B4[7] = {5179. / 57600, 0, 7571. / 16695, 393. / 640, -92097. / 339200, 187. / 2100, 1. / 40};
static void rhsT(bool var, const std::vector<double>& y, std::vector<double>& k) {
  k.assign(y.size(), 0.0);
  if (!var) { double f[5]; field5<double>(y.data(), f); for (int i = 0; i < 5; ++i) k[i] = f[i]; return; }
  Du<double> zd[5], fd[5]; for (int i = 0; i < 5; ++i) { zd[i] = Du<double>(y[i]); zd[i].d[i] = 1; } field5<Du<double>>(zd, fd);
  for (int i = 0; i < 5; ++i) k[i] = fd[i].v;
  for (int c = 0; c < 5; ++c) for (int i = 0; i < 5; ++i) { double a = 0; for (int j = 0; j < 5; ++j) a += fd[i].d[j] * y[5 + 5 * c + j]; k[5 + 5 * c + i] = a; } }
static bool advanceT(bool var, std::vector<double>& y, double& t, double t1, double& h) {
  int n = y.size(); std::vector<std::vector<double>> K(7); std::vector<double> yt(n), yn(n);
  while (t < t1) { double hh = std::min(h, t1 - t);
    for (int st = 0; st < 7; ++st) { for (int i = 0; i < n; ++i) { double a = y[i]; for (int j = 0; j < st; ++j) a += hh * AA[st][j] * K[j][i]; yt[i] = a; } rhsT(var, yt, K[st]); }
    double err = 0; for (int i = 0; i < n; ++i) { double a5 = y[i], a4 = y[i]; for (int j = 0; j < 7; ++j) { a5 += hh * B5[j] * K[j][i]; a4 += hh * B4[j] * K[j][i]; } yn[i] = a5;
      if (i < 5) err = std::max(err, std::fabs(a5 - a4) / (1e-12 * (1 + std::max(std::fabs(y[i]), std::fabs(a5))))); }
    if (!std::isfinite(err)) return false;
    if (err <= 1) { t += hh; y = yn; }
    h = hh * std::min(5.0, std::max(0.2, err == 0 ? 5 : 0.9 * std::pow(err, -0.2))); if (h < 1e-12) return false; }
  return true; }

// ---------------- T3 (ROUTE3_T_TESTS_PREREG.md, 91e8a33): the ball's first-order effect. J1 by the variational equations; its
// derivatives in the section coordinates (a, b) = (x, p_x) by central differences (h 1e-6), third by second differences (h 1e-4).
static bool J1at(const double* u, double T, double J[25]) { double z[5]; lift<double>(u, z); std::vector<double> y(30, 0.0);
  for (int i = 0; i < 5; ++i) { y[i] = z[i]; y[5 + 5 * i + i] = 1; } double t = 0, h = 1e-3; if (!advanceT(true, y, t, T, h)) return false;
  for (int e = 0; e < 25; ++e) J[e] = y[5 + e]; return true; }
static double maxabs(const double* a, int n) { double m = 0; for (int i = 0; i < n; ++i) m = std::max(m, std::fabs(a[i])); return m; }
static int ballnorm(double X, double PX, double B, double T, double r) {
  double u0[3] = {X, PX, B}, J0[25]; if (!J1at(u0, T, J0)) { std::printf("BALL FAIL at centre\n"); return 4; }
  double nK = 0, nD3 = 0;
  for (int a = 0; a < 2; ++a) { double up[3] = {X, PX, B}, um[3] = {X, PX, B}, Jp[25], Jm_[25], K[25]; double hh = 1e-6; up[a] += hh; um[a] -= hh;
    J1at(up, T, Jp); J1at(um, T, Jm_); for (int e = 0; e < 25; ++e) K[e] = (Jp[e] - Jm_[e]) / (2 * hh); nK = std::max(nK, maxabs(K, 25));
    double h3 = 1e-4; double u2p[3] = {X, PX, B}, u2m[3] = {X, PX, B}, J2p[25], J2m[25], D3[25]; u2p[a] += h3; u2m[a] -= h3; J1at(u2p, T, J2p); J1at(u2m, T, J2m);
    for (int e = 0; e < 25; ++e) D3[e] = (J2p[e] - 2 * J0[e] + J2m[e]) / (h3 * h3); nD3 = std::max(nD3, maxabs(D3, 25)); }
  { double h3 = 1e-4, D3[25], Jpp[25], Jpm[25], Jmp[25], Jmm[25]; double a1[3] = {X + h3, PX + h3, B}, a2[3] = {X + h3, PX - h3, B}, a3[3] = {X - h3, PX + h3, B}, a4[3] = {X - h3, PX - h3, B};
    J1at(a1, T, Jpp); J1at(a2, T, Jpm); J1at(a3, T, Jmp); J1at(a4, T, Jmm); for (int e = 0; e < 25; ++e) D3[e] = (Jpp[e] - Jpm[e] - Jmp[e] + Jmm[e]) / (4 * h3 * h3); nD3 = std::max(nD3, maxabs(D3, 25)); }
  double nJ = maxabs(J0, 25);
  std::printf("BALL x %.17g px %.17g beta %.6g T %.10g : |J1| %.4e |dJ1/d(a,b)| %.4e |d2J1| %.4e ; r %.3e : eps1 %.4e eps1/|J1| %.4e eps2 %.4e\n", X, PX, B, T, nJ, nK, nD3, r, nK * r, nK * r / nJ, nD3 * r);
  return 0; }
static int ballctl() {   // control: Kerr periodic orbit, one period; variational J1 against central differences of the flow
  double T = 107.616272269583, u0[3] = {2.75, 0, 0}, J0[25]; J1at(u0, T, J0); double worst[2] = {0, 0};
  for (int k = 0; k < 2; ++k) { double hh = k == 0 ? 1e-6 : 1e-14;
    for (int a = 0; a < 2; ++a) { double up[3] = {2.75, 0, 0}, um[3] = {2.75, 0, 0}, zp[5], zm[5], z0[5]; up[a] += hh; um[a] -= hh; lift<double>(up, zp); lift<double>(um, zm); lift<double>(u0, z0);
      std::vector<double> yp(zp, zp + 5), ym(zm, zm + 5); double t = 0, h = 1e-3; advanceT(false, yp, t, T, h); t = 0; h = 1e-3; advanceT(false, ym, t, T, h);
      double dz[5]; for (int i = 0; i < 5; ++i) dz[i] = (zp[i] - zm[i]) / (2 * hh);   /* the lifted initial direction */
      for (int i = 0; i < 4; ++i) { double fd = (yp[i] - ym[i]) / (2 * hh), va = 0; for (int c = 0; c < 5; ++c) va += J0[5 * c + i] * dz[c];
        worst[k] = std::max(worst[k], std::fabs(fd - va) / std::max(1.0, std::fabs(va))); } } }
  bool ok = worst[0] <= 1e-6, plant = worst[1] > 1e-4;
  std::printf("BALLCTL h 1e-6 max rel diff %.3e (<= 1e-6: %s) ; planted h 1e-14 %.3e (> 1e-4: %s) ; READING %s\n", worst[0], ok ? "yes" : "no", worst[1], plant ? "yes" : "no", ok && plant ? "PASS" : "FAIL");
  return ok && plant ? 0 : 1; }

int main(int argc, char** argv) {
  if (argc >= 2 && std::string(argv[1]) == "ballctl") return ballctl();
  if (argc >= 7 && std::string(argv[1]) == "ballnorm") return ballnorm(std::atof(argv[2]), std::atof(argv[3]), std::atof(argv[4]), std::atof(argv[5]), std::atof(argv[6]));
  if (argc < 4) { std::fprintf(stderr, "usage: tm_wall N K J [frameoff]\n"); return 2; }
  NDEG = std::atoi(argv[1]); int K = std::atoi(argv[2]), J = std::atoi(argv[3]); bool frame = true, abLeft = false, curve = true, dprime = false; for (int a = 4; a < argc; ++a) { std::string o = argv[a]; if (o == "frameoff") frame = false; else if (o == "dprime") dprime = true; else if (o == "leg" && a + 5 < argc) { CA[0] = std::atof(argv[a + 1]); CA[1] = 0; CB[0] = std::atof(argv[a + 2]); CB[1] = 0; TSTOP = std::atof(argv[a + 3]); BBAR = std::atof(argv[a + 4]); R3[0] = R3[1] = 0; R3[2] = std::atof(argv[a + 5]) / 2; a += 5; } else if (o == "ableft") { abLeft = true; curve = false; } else if (o == "fullset") curve = false; else { std::fprintf(stderr, "bad option %s\n", argv[a]); return 2; } }
  if (NDEG < 1 || NDEG > NMAX || J < 0 || J >= K) { std::fprintf(stderr, "bad args\n"); return 2; }
  auto T0 = std::chrono::steady_clock::now();
  if (dprime) {   /* T1 control: the derivative loop on a known polynomial 1 + 2s + 3s^2 + 4s^3 + 5s^4 must give 2 + 6s + 12s^2 + 20s^3 */
    TM a(1); for (int k = 1; k <= std::min(4, NDEG); ++k) a.c[k] = k + 1; double worst = 0;
    for (int q = 0; q <= 256; ++q) { double sv = -1 + q / 128.0, v = 0, ex = 0; for (int k = NDEG; k >= 1; --k) v = v * sv + k * a.c[k]; for (int k = std::min(4, NDEG); k >= 1; --k) ex = ex * sv + k * (k + 1.0); worst = std::max(worst, std::fabs(v - ex) / std::max(1.0, std::fabs(ex))); }
    std::printf("DCTL derivative of a known polynomial: max rel error %.3e -> %s\n", worst, worst <= 1e-12 ? "PASS" : "FAIL"); if (worst > 1e-12) return 5; }
  double rp = R3[2] / K, zc = -R3[2] + (2 * J + 1) * rp;   // piece: z_beta = zc + rp s
  std::vector<double> grid; for (int g = 0; g < TSTOP; ++g) grid.push_back(g); grid.push_back(TSTOP); int ng = grid.size();
  std::printf("RUN tm_wall N %d K %d J %d frame %s set %s h 0.02 (float prototype, NOT rigorous) zc %.6e rp %.6e\n", NDEG, K, J, frame ? "QR" : "off", curve ? "beta-curve" : (abLeft ? "full,ab-in-leftover" : "full,ab-via-J1"), zc, rp); std::fflush(stdout);
  // ---- truth: x over the cloud; J1 entries over 33 points of the beta curve
  auto toU = [&](double za, double zb, double zbeta, double* u) { u[0] = CA[0] + za + CA[1] * zbeta; u[1] = CB[0] + zb + CB[1] * zbeta; u[2] = BBAR + zbeta; };
  std::vector<double> xlo(ng, INFINITY), xhi(ng, -INFINITY), xclo(ng, INFINITY), xchi(ng, -INFINITY); std::vector<std::array<double, 25>> jlo(ng), jhi(ng);
  for (auto& a : jlo) a.fill(INFINITY); for (auto& a : jhi) a.fill(-INFINITY);
  std::vector<std::array<double, 25>> dlo(ng), dhi(ng), dmid(ng); for (auto& a : dlo) a.fill(INFINITY); for (auto& a : dhi) a.fill(-INFINITY);
  { std::mt19937_64 rng(20261209 + 1000 * K + J); std::uniform_real_distribution<double> uni(-1, 1); int bad = 0;
    for (int p = 0; p < 264; ++p) { double za, zb, zbe; if (p < 256) { za = R3[0] * uni(rng); zb = R3[1] * uni(rng); zbe = zc + rp * uni(rng); }
      else { int c = p - 256; za = R3[0] * ((c & 1) ? 1 : -1); zb = R3[1] * ((c & 2) ? 1 : -1); zbe = zc + rp * ((c & 4) ? 1 : -1); }
      double u[3], z[5]; toU(za, zb, zbe, u); lift<double>(u, z); std::vector<double> y(z, z + 5); double t = 0, h = 1e-3;
      for (int g = 0; g < ng; ++g) { if (g && !advanceT(false, y, t, grid[g], h)) { ++bad; break; } xlo[g] = std::min(xlo[g], y[0]); xhi[g] = std::max(xhi[g], y[0]); } }
    for (int p = 0; p <= 32; ++p) { double s = -1 + p / 16.0, u[3], z[5]; toU(0, 0, zc + rp * s, u); lift<double>(u, z);
      std::vector<double> y(30, 0.0); for (int i = 0; i < 5; ++i) { y[i] = z[i]; y[5 + 5 * i + i] = 1; } double t = 0, h = 1e-3;
      for (int g = 0; g < ng; ++g) { if (g && !advanceT(true, y, t, grid[g], h)) { ++bad; break; }
        for (int e = 0; e < 25; ++e) { double v = y[5 + e]; /* e = 5 c + i: d z_i / d z0_c */ if (e == 0) { xclo[g] = std::min(xclo[g], y[0]); xchi[g] = std::max(xchi[g], y[0]); } jlo[g][e] = std::min(jlo[g][e], v); jhi[g][e] = std::max(jhi[g][e], v); } } }
    if (dprime) for (int p = 0; p <= 32; ++p) { double s = -1 + p / 16.0, hd = 1e-6; std::vector<std::vector<double>> yy(2);   /* T1: D' truth by central differences in beta */
      for (int sg = 0; sg < 2; ++sg) { double u[3], z[5]; toU(0, 0, zc + rp * s + (sg ? -hd : hd), u); lift<double>(u, z); yy[sg].assign(30, 0.0); for (int i = 0; i < 5; ++i) { yy[sg][i] = z[i]; yy[sg][5 + 5 * i + i] = 1; } }
      double tt[2] = {0, 0}, hh2[2] = {1e-3, 1e-3};
      for (int g = 0; g < ng; ++g) { if (g) for (int sg = 0; sg < 2; ++sg) advanceT(true, yy[sg], tt[sg], grid[g], hh2[sg]);
        for (int e = 0; e < 25; ++e) { double v = (yy[0][5 + e] - yy[1][5 + e]) / (2 * hd); dlo[g][e] = std::min(dlo[g][e], v); dhi[g][e] = std::max(dhi[g][e], v); if (p == 16) dmid[g][e] = v; } } }
    std::printf("TRUTH 264 cloud points + 33 curve points (variational) done, %d failed, wall %.1f s\n", bad, std::chrono::duration<double>(std::chrono::steady_clock::now() - T0).count()); std::fflush(stdout); }
  // ---- the enclosure: z(s) and J1(s) as Taylor models, leftover in a QR frame
  TM z[5], Jm[5][5], Lab[5][2]; double Q[5][5] = {{0}}, rz[5] = {0}, rJ[5][5] = {{0}};   // rJ[c][.]: column c's leftover coefficients
  { TM u[3]; u[0] = TM(CA[0] + CA[1] * zc); u[0].c[1] = CA[1] * rp; u[1] = TM(CB[0] + CB[1] * zc); u[1].c[1] = CB[1] * rp; u[2] = TM(BBAR + zc); u[2].c[1] = rp;
    // amendment 2: the (a, b) directions to first order through the tracked J1: z = P(s) + J1(s) Lab(s) e, |e_c| <= r3_c.
    // Lab = d z0 / d(a, b) as Taylor models (the lift with dual tangents in a and b). 'ableft' = the registered start
    // (the (a, b) box in the leftover through the lift's Jacobian at the piece centre), kept for the record.
    { Du<TM> ud[3], zd[5]; for (int i = 0; i < 3; ++i) { ud[i] = Du<TM>(u[i]); if (i < 2) ud[i].d[i] = TM(1); } lift<Du<TM>>(ud, zd);
      for (int i = 0; i < 5; ++i) { z[i] = zd[i].v; Lab[i][0] = zd[i].d[0]; Lab[i][1] = zd[i].d[1]; Lab[i][0].r = Iv(0); Lab[i][1].r = Iv(0); } }
    for (int i = 0; i < 5; ++i) { rz[i] = mag(z[i].r); z[i].r = Iv(0); Q[i][i] = 1;
      if (abLeft) rz[i] += std::fabs(Lab[i][0].c[0]) * R3[0] + std::fabs(Lab[i][1].c[0]) * R3[1]; }
    for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) Jm[i][j] = TM(i == j ? 1.0 : 0.0); }
  const double h = 0.02; const double D2 = std::getenv("TMW_D2") ? std::atof(std::getenv("TMW_D2")) : 20.0; /* TMW_D2: development diagnostic override only */ double t = 0; int gi = 1; double worstX = 0, worstJ = 0, tWX = 0, tWJ = 0, worstD = 0, tWD = 0, worstDerr = 0; std::string fail;
  auto sampled = [](const TM& a) { double lo = INFINITY, hi = -INFINITY; for (int i = 0; i <= 256; ++i) { double s = -1 + i / 128.0, v = 0; for (int k = NDEG; k >= 0; --k) v = v * s + a.c[k]; lo = std::min(lo, v); hi = std::max(hi, v); } return hi - lo + (a.r.hi - a.r.lo); };
  auto report = [&](int g) {
    double Lz[5]; for (int i = 0; i < 5; ++i) { Lz[i] = 0; for (int j = 0; j < 5; ++j) Lz[i] += std::fabs(Q[i][j]) * rz[j]; }
    TM V0 = TM(0), V1 = TM(0); for (int j = 0; j < 5; ++j) { V0 = V0 + Jm[0][j] * Lab[j][0]; V1 = V1 + Jm[0][j] * Lab[j][1]; }
    double plo = INFINITY, phi = -INFINITY; for (int q = 0; q <= 256; ++q) { double sv = -1 + q / 128.0, pv = 0, a0 = 0, a1 = 0;
      for (int k = NDEG; k >= 0; --k) { pv = pv * sv + z[0].c[k]; a0 = a0 * sv + V0.c[k]; a1 = a1 * sv + V1.c[k]; }
      double sp = (abLeft || curve) ? 0 : std::fabs(a0) * R3[0] + std::fabs(a1) * R3[1]; plo = std::min(plo, pv - sp); phi = std::max(phi, pv + sp); }
    double xe = phi - plo + 2 * Lz[0] + (V0.r.hi - V0.r.lo) * R3[0] + (V1.r.hi - V1.r.lo) * R3[1], xt = curve ? xchi[g] - xclo[g] : xhi[g] - xlo[g];
    double je = 0, jt = 0, jpoly = 0, jleft = 0; for (int c = 0; c < 5; ++c) for (int i = 0; i < 5; ++i) { double L = 0; for (int j = 0; j < 5; ++j) L += std::fabs(Q[i][j]) * rJ[c][j];
      je = std::max(je, sampled(Jm[i][c]) + 2 * L); jpoly = std::max(jpoly, sampled(Jm[i][c])); jleft = std::max(jleft, 2 * L); jt = std::max(jt, jhi[g][5 * c + i] - jlo[g][5 * c + i]); }
    double rx = xt > 1e-14 ? xe / xt : 0, rj = jt > 0 ? je / jt : 0;   /* T2 fix: a fixed start has true x width 0 at t 0; the ratio is read only where the truth is positive */ if (rx > worstX) { worstX = rx; tWX = grid[g]; } if (rj > worstJ) { worstJ = rj; tWJ = grid[g]; }
    if (dprime) { double de = 0, dt = 0, derr = 0; for (int c = 0; c < 5; ++c) for (int i = 0; i < 5; ++i) { const TM& a = Jm[i][c]; double lo = INFINITY, hi = -INFINITY, d0 = a.c[1] / rp;
          for (int q = 0; q <= 256; ++q) { double sv = -1 + q / 128.0, v = 0; for (int k = NDEG; k >= 1; --k) v = v * sv + k * a.c[k]; v /= rp; lo = std::min(lo, v); hi = std::max(hi, v); }
          de = std::max(de, hi - lo); dt = std::max(dt, dhi[g][5 * c + i] - dlo[g][5 * c + i]); derr = std::max(derr, std::fabs(d0 - dmid[g][5 * c + i])); }
        double rd = dt > 0 ? de / dt : 0; if (rd > worstD) { worstD = rd; tWD = grid[g]; } worstDerr = std::max(worstDerr, derr);
        std::printf("TMD t %.4f Denc %.4e Dtrue %.4e rD %.4g centre_err %.3e\n", grid[g], de, dt, rd, derr); }
    std::printf("TMW t %.4f xenc %.4e xtrue %.4e rx %.4g Jenc %.4e Jtrue %.4e rJ %.4g Jpoly %.3e Jleft %.3e\n", grid[g], xe, xt, rx, je, jt, rj, jpoly, jleft); std::fflush(stdout);
    if (!(rx < 1e6) || !(rj < 1e6)) throw std::runtime_error("ratio above 1e6 or non-finite"); };
  try {
    report(0);
    while (gi < ng) {
      double hh = std::min(h, grid[gi] - t); if (hh < 1e-12) { report(gi); ++gi; continue; }
      // RK4 on (z, J1), all Taylor-model arithmetic
      auto evalF = [&](const TM* zs, TM* f, TM A[5][5]) { Du<TM> zd[5], fd[5]; for (int i = 0; i < 5; ++i) { zd[i] = Du<TM>(zs[i]); zd[i].d[i] = TM(1); }
        field5<Du<TM>>(zd, fd); for (int i = 0; i < 5; ++i) { f[i] = fd[i].v; for (int j = 0; j < 5; ++j) A[i][j] = fd[i].d[j]; } };
      auto mulJ = [](TM A[5][5], TM X[5][5], TM O[5][5]) { for (int i = 0; i < 5; ++i) for (int c = 0; c < 5; ++c) { TM s(0); for (int j = 0; j < 5; ++j) if (!(A[i][j].c[0] == 0 && csum(A[i][j]) == 0 && A[i][j].r.lo == 0 && A[i][j].r.hi == 0)) s = s + A[i][j] * X[j][c]; O[i][c] = s; } };
      TM f1[5], f2[5], f3[5], f4[5], A1[5][5], A2[5][5], A3[5][5], A4[5][5], k1[5][5], k2[5][5], k3[5][5], k4[5][5], zs[5], Js[5][5];
      evalF(z, f1, A1); mulJ(A1, Jm, k1);
      for (int i = 0; i < 5; ++i) { zs[i] = z[i] + TM(hh / 2) * f1[i]; for (int c = 0; c < 5; ++c) Js[i][c] = Jm[i][c] + TM(hh / 2) * k1[i][c]; }
      evalF(zs, f2, A2); mulJ(A2, Js, k2);
      for (int i = 0; i < 5; ++i) { zs[i] = z[i] + TM(hh / 2) * f2[i]; for (int c = 0; c < 5; ++c) Js[i][c] = Jm[i][c] + TM(hh / 2) * k2[i][c]; }
      evalF(zs, f3, A3); mulJ(A3, Js, k3);
      for (int i = 0; i < 5; ++i) { zs[i] = z[i] + TM(hh) * f3[i]; for (int c = 0; c < 5; ++c) Js[i][c] = Jm[i][c] + TM(hh) * k3[i][c]; }
      evalF(zs, f4, A4); mulJ(A4, Js, k4);
      double ez[5], eJ[5][5];
      for (int i = 0; i < 5; ++i) { z[i] = z[i] + TM(hh / 6) * (f1[i] + TM(2) * f2[i] + TM(2) * f3[i] + f4[i]);
        double m = 0.5 * (z[i].r.lo + z[i].r.hi); z[i].c[0] += m; ez[i] = 0.5 * (z[i].r.hi - z[i].r.lo); z[i].r = Iv(0);
        for (int c = 0; c < 5; ++c) { Jm[i][c] = Jm[i][c] + TM(hh / 6) * (k1[i][c] + TM(2) * k2[i][c] + TM(2) * k3[i][c] + k4[i][c]);
          double mj = 0.5 * (Jm[i][c].r.lo + Jm[i][c].r.hi); Jm[i][c].c[0] += mj; eJ[c][i] = 0.5 * (Jm[i][c].r.hi - Jm[i][c].r.lo); Jm[i][c].r = Iv(0); } }
      // one-step map M over the set (interval matrix from A2's range), with the estimated leftover coupling
      double Lz = 0; for (int i = 0; i < 5; ++i) { double s = 0; for (int j = 0; j < 5; ++j) s += std::fabs(Q[i][j]) * rz[j]; Lz = std::max(Lz, s); }
      Iv A[5][5], M[5][5], P[5][5]; for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) { Iv r = range(A2[i][j]); A[i][j] = Iv(r.lo * hh, r.hi * hh);   /* amendment 1: no widening by the leftover */ M[i][j] = Iv(i == j ? 1.0 : 0.0) + A[i][j]; P[i][j] = A[i][j]; }
      for (int p = 2; p <= 4; ++p) { Iv N_[5][5]; for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) { Iv s(0); for (int q = 0; q < 5; ++q) s = s + P[i][q] * A[q][j]; N_[i][j] = s * Iv(1.0 / p); }
        for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) { P[i][j] = N_[i][j]; M[i][j] = M[i][j] + N_[i][j]; } }
      Iv C[5][5]; for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) { Iv s(0); for (int q = 0; q < 5; ++q) s = s + M[i][q] * Iv(Q[q][j]); C[i][j] = s; }
      double Qn[5][5]; if (frame) { double Mc[5][5]; for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) Mc[i][j] = 0.5 * (C[i][j].lo + C[i][j].hi);
          for (int j = 0; j < 5; ++j) { double v[5]; for (int i = 0; i < 5; ++i) v[i] = Mc[i][j];   // Gram-Schmidt on mid(M Q)'s columns
            for (int p = 0; p < j; ++p) { double d = 0; for (int i = 0; i < 5; ++i) d += v[i] * Qn[i][p]; for (int i = 0; i < 5; ++i) v[i] -= d * Qn[i][p]; }
            double nr = 0; for (int i = 0; i < 5; ++i) nr += v[i] * v[i]; nr = std::sqrt(nr);
            if (nr < 1e-300) { for (int i = 0; i < 5; ++i) v[i] = (i == j); nr = 1; for (int p = 0; p < j; ++p) { double d = 0; for (int i = 0; i < 5; ++i) d += v[i] * Qn[i][p]; for (int i = 0; i < 5; ++i) v[i] -= d * Qn[i][p]; } nr = 0; for (int i = 0; i < 5; ++i) nr += v[i] * v[i]; nr = std::sqrt(nr); }
            for (int i = 0; i < 5; ++i) Qn[i][j] = v[i] / nr; } }
      else for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) Qn[i][j] = (i == j);
      double T_[5][5], Tq[5][5]; for (int a = 0; a < 5; ++a) for (int b = 0; b < 5; ++b) { Iv s(0); for (int i = 0; i < 5; ++i) s = s + Iv(Qn[i][a]) * C[i][b]; T_[a][b] = mag(s); Tq[a][b] = std::fabs(Qn[b][a]); }
      double dab = 0; if (!abLeft && !curve) for (int i = 0; i < 5; ++i) { double a = 0; for (int c = 0; c < 2; ++c) { TM V(0); for (int j = 0; j < 5; ++j) V = V + Jm[i][j] * Lab[j][c]; a += mag(range(V)) * R3[c]; } dab = std::max(dab, a); }
      double so = 0.5 * hh * D2 * (abLeft ? Lz * Lz : dab * dab);   /* amendment 1: second-order Taylor term, added once; amendment 2: |delta| = the (a, b) image |J1 Lab| r (the leftover is truncation residue only) */
      double nz[5]; for (int a = 0; a < 5; ++a) { double s = 0; for (int b = 0; b < 5; ++b) s += T_[a][b] * rz[b] + Tq[a][b] * (ez[b] + so); nz[a] = s; }
      for (int c = 0; c < 5; ++c) { double jc = 0; for (int i = 0; i < 5; ++i) jc = std::max(jc, mag(range(Jm[i][c]))); double cp = 0 * jc;   /* amendment 1: no coupling into J1 (J1 truth is on the beta curve) */
        double nj[5]; for (int a = 0; a < 5; ++a) { double s = 0; for (int b = 0; b < 5; ++b) s += T_[a][b] * rJ[c][b] + Tq[a][b] * (eJ[c][b] + cp); nj[a] = s; } std::memcpy(rJ[c], nj, sizeof nj); }
      std::memcpy(rz, nz, sizeof nz); std::memcpy(Q, Qn, sizeof Q);
      t += hh; if (std::fabs(t - grid[gi]) < 1e-9) { t = grid[gi]; report(gi); ++gi; }
    }
  } catch (std::exception& e) { fail = e.what(); }
  double wall = std::chrono::duration<double>(std::chrono::steady_clock::now() - T0).count();
  if (dprime) std::printf("TMDEND worst rD %.4g at t %.1f ; worst centre error %.3e\n", worstD, tWD, worstDerr);
  if (fail.empty()) std::printf("TMWEND N %d K %d J %d frame %s reaches T_stop ; worst rx %.4g at t %.1f ; worst rJ %.4g at t %.1f ; wall %.1f s\n", NDEG, K, J, frame ? "QR" : "off", worstX, tWX, worstJ, tWJ, wall);
  else std::printf("TMWFAIL N %d K %d J %d frame %s at t %.4f (%s) ; worst rx %.4g worst rJ %.4g before ; wall %.1f s\n", NDEG, K, J, frame ? "QR" : "off", t, fail.c_str(), worstX, worstJ, wall);
  return fail.empty() ? 0 : 4;
}
