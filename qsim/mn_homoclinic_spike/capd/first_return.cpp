// first_return.cpp -- MN, first-return check (first_return/FIRST_RETURN_PREREG.md). MPFR intervals only, under proof_guard.h.
// For one start box and one Tstop: no upward crossing (y = 0, ydot >= 0) in (0, Tstop]. Each step's WHOLE enclosure is
// examined. Field, constants, lift, domain checks, set type (C0 triplet), precision, order and tolerance are s2_main.cpp's.
// Spec keys: beta prec order tol tag Tstop ysec, and either "c T delta" (cone hull box) or "z r" (ball).
// ysec is a PLANT key (0 for targets): the function tested is y - ysec.  rc 0 CLEAR, 3 REFUSED, 1 error.
// Claude Opus 5.5 (Quantum), 2026-12-03.
#include "capd/capdlib.h"
#include "capd/mpcapdlib.h"
#include <gmp.h>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include "proof_guard.h"

using capd::MpInterval;
using capd::autodiff::Node;
typedef capd::MpFloat R;
typedef capd::MpIVector IV;
typedef capd::MpIMatrix IM;

struct RepAccess : capd::multiPrec::MpReal { static constexpr auto rep = &RepAccess::mpfr_rep; };
static MpInterval Q(const std::string& s0) {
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
  mpq_t q; mpq_init(q);
  if (mpq_set_str(q, qs.c_str(), 10) != 0) throw std::runtime_error("bad rational: " + s0);
  mpq_canonicalize(q);
  R lo, hi; mpfr_set_q(lo.*RepAccess::rep, q, MPFR_RNDD); mpfr_set_q(hi.*RepAccess::rep, q, MPFR_RNDU); mpq_clear(q);
  return MpInterval(lo, hi);
}
static std::string bnd(const R& r, bool up) { char* s = nullptr; mpfr_asprintf(&s, up ? "%.24RUe" : "%.24RDe", r.*RepAccess::rep); std::string o(s); mpfr_free_str(s); return o; }
static std::string iv(const MpInterval& x) { return "[" + bnd(x.leftBound(), false) + "," + bnd(x.rightBound(), true) + "]"; }
static std::string mid40(const MpInterval& x) { R m = x.mid().leftBound(); char* s = nullptr; mpfr_asprintf(&s, "%.40Re", m.*RepAccess::rep); std::string o(s); mpfr_free_str(s); return o; }
static double dbl(const R& r) { return mpfr_get_d(r.*RepAccess::rep, MPFR_RNDN); }
static MpInterval mag(const MpInterval& a) { R l = a.leftBound(), h = a.rightBound(); if (l < 0) l = -l; if (h < 0) h = -h; return MpInterval(l > h ? l : h); }
static MpInterval sym(const MpInterval& r) { return MpInterval(-r.rightBound(), r.rightBound()); }

inline Node mn_exp(const Node& a) { return capd_proof::node_exp(a); }
inline MpInterval mn_exp(const MpInterval& a) { return exp(a); }
#include "gen/mn_field.h"
static MpInterval MNC[5];
void mn_vf(Node, Node in[], int, Node o[], int, Node par[], int) { Node c[5] = {par[0], par[1], par[2], par[3], par[4]}; mn_field<Node>(in, o, c); }
static MpInterval mn_Hi(const IV& x) { MpInterval in[4] = {x[0], x[1], x[2], x[3]}, out[1]; mn_H<MpInterval>(in, out, MNC); return out[0]; }
static void mn_domain(const IV& b) {
  capd_proof::require_finite_all(b, "S4 enclosure");
  const MpInterval &x = b[0], &y = b[1];
  if (!((x - 1).leftBound() >= MpInterval(1) / 20)) throw std::runtime_error("S4: x - 1 < 0.05 possible");
  if (!((x * x + y * y - 1).leftBound() >= MpInterval(1) / 4)) throw std::runtime_error("S4: R^2 < 0.25 possible");
  if (!((1 - y * y).leftBound() > 0)) throw std::runtime_error("S4: 1 - y^2 > 0 not certified");
  MpInterval in[2] = {x, y}, out[1];
  mn_B<MpInterval>(in, out, MNC); capd_proof::require_finite(out[0], "S4 B");
  if (!(out[0].leftBound() > 0)) throw std::runtime_error("S4: B > 0 not certified");
  MpInterval d = MpInterval(1) / 40, xi[2] = {x + sym(d), y + sym(d)};
  mn_gpp<MpInterval>(xi, out, MNC); capd_proof::require_finite(out[0], "S4 g_phiphi");
  if (!(out[0].leftBound() > 0)) throw std::runtime_error("S4: g_phiphi > 0 on the inflated box not certified");
}
static std::string hx(const R& r) { char* c = nullptr; mpfr_asprintf(&c, "%Ra", r.*RepAccess::rep); std::string o(c); mpfr_free_str(c); return o; }
static int ORDER = 20; static double TOL = 1e-24;
static void settol(capd::MpIOdeSolver& s) { s.setAbsoluteTolerance(TOL); s.setRelativeTolerance(TOL); }   // step control only
static double T0;
static double now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

struct Spec { std::map<std::string, std::vector<std::string>> kv; bool has(const std::string& k) const { return kv.count(k); }
  const std::vector<std::string>& v(const std::string& k) const { auto it = kv.find(k); if (it == kv.end()) throw std::runtime_error("spec: missing " + k); return it->second; }
  MpInterval q(const std::string& k, size_t i = 0) const { return Q(v(k).at(i)); }
  double d(const std::string& k) const { return std::stod(v(k).at(0)); }
  int n(const std::string& k) const { return std::stoi(v(k).at(0)); } };
static Spec readspec(const char* fn) {
  Spec S; std::ifstream in(fn); if (!in) throw std::runtime_error("cannot open spec"); std::string line;
  while (std::getline(in, line)) { if (line.empty() || line[0] == '#') continue; std::istringstream ss(line); std::string k, t; ss >> k; std::vector<std::string> vals; while (ss >> t) vals.push_back(t); S.kv[k] = vals; }
  return S;
}

static std::string hiv(const MpInterval& x) { return hx(x.leftBound()) + " " + hx(x.rightBound()); }
static int run(capd::MpIMap& f, const Spec& S) {
  const std::string tag = S.v("tag")[0]; const double Ts = S.d("Tstop"); const MpInterval ysec = S.q("ysec");
  const bool plant = !(ysec.leftBound() == 0 && ysec.rightBound() == 0);
  MpInterval x, px;
  if (S.has("delta")) {
    MpInterval d = S.q("delta"), T0 = S.q("T", 0), T1 = S.q("T", 1), T2 = S.q("T", 2), T3 = S.q("T", 3);
    x = S.q("c", 0) + sym((mag(T0) + mag(T1)) * d); px = S.q("c", 1) + sym((mag(T2) + mag(T3)) * d);
  } else { MpInterval r = S.q("r"); x = S.q("z", 0) + sym(r); px = S.q("z", 1) + sym(r); }
  MpInterval lin[2] = {x, MpInterval(0)}, lo[3]; mn_lift<MpInterval>(lin, lo, MNC);
  MpInterval rad = (MpInterval(-1) - lo[0] * px * px - 2 * lo[2]) / lo[1];
  if (!(rad.leftBound() > 0)) throw std::runtime_error("lift radicand > 0 not certified");
  IV X0(4); X0[0] = x; X0[1] = MpInterval(0); X0[2] = px; X0[3] = sqrt(rad);
  capd_proof::require_finite_all(X0, "X0");
  std::printf("BOX %s ysec %s%s\n", tag.c_str(), S.v("ysec")[0].c_str(), plant ? " PLANTED(section)" : "");
  for (int i = 0; i < 4; ++i) std::printf("X0 %d %s\n", i, hiv(X0[i]).c_str());
  { char b[64]; std::snprintf(b, sizeof b, "%a", Ts); std::printf("TSTOP %s\n", b); }
  capd::MpIOdeSolver solver(f, ORDER); settol(solver); capd::MpITimeMap tm(solver); tm.stopAfterStep(true);
  capd::MpC0TripletonSet s(X0); MpInterval T(Ts); long k = 0; int ninit = 0, ndown = 0; bool initial = !plant; MpInterval tprev = s.getCurrentTime();
  do {
    tm(T, s); const IV e = s.getLastEnclosure(); mn_domain(e); ++k;
    MpInterval tcur = s.getCurrentTime(), y = e[1] - ysec; capd_proof::require_finite(y, "y"); capd_proof::require_finite(tcur, "t");
    const bool touch = !(capd_proof::certainly_less(MpInterval(0), y) || capd_proof::certainly_less(y, MpInterval(0)));
    std::printf("STEP %ld t0 %s t1 %s y %s", k, hiv(tprev).c_str(), hiv(tcur).c_str(), hiv(y).c_str());
    if (touch) {
      MpInterval in[4] = {e[0], e[1], e[2], e[3]}, fo[4]; mn_field<MpInterval>(in, fo, MNC); capd_proof::require_finite(fo[1], "ydot");
      const bool up = capd_proof::certainly_less(MpInterval(0), fo[1]), dn = capd_proof::certainly_less(fo[1], MpInterval(0));
      std::printf(" ydot %s %s\n", hiv(fo[1]).c_str(), initial ? "TOUCH-INITIAL" : "TOUCH"); std::fflush(stdout);
      if (initial) { ++ninit; if (!up) { std::printf("REFUSED INITIAL step %ld : ydot > 0 not certified in the initial group\n", k); return 3; } }
      else { if (!dn) { std::printf("REFUSED %s step %ld : a later touching step has ydot not certainly < 0\n", up ? "UPWARD" : "INDEFINITE", k); return 3; } ++ndown; }
    } else {
      std::printf("\n");
      if (initial) { if (ninit == 0 || !capd_proof::certainly_less(MpInterval(0), y)) { std::printf("REFUSED INITIAL step %ld : the initial group does not end with y > 0\n", k); return 3; } initial = false; }
    }
    tprev = tcur;
  } while (!tm.completed());
  IV c = (IV)s; capd_proof::require_finite_all(c, "end set"); MpInterval ye = c[1] - ysec;
  std::printf("END y %s\n", hiv(ye).c_str());
  if (initial) { std::printf("REFUSED INITIAL : the initial group never ended\n"); return 3; }
  if (ndown < 1) { std::printf("INVALID no downward touching step seen\n"); return 4; }
  if (!capd_proof::certainly_less(ye, MpInterval(0))) { std::printf("REFUSED YEND : y(Tstop) < 0 not certified\n"); return 3; }
  std::printf("RESULT first_return %s CLEAR steps %ld initial %d downward %d\n", tag.c_str(), k, ninit, ndown); return 0;
}
int main(int argc, char** argv) {
  try {
    T0 = now();
    if (argc < 2) { std::cerr << "usage: first_return spec\n"; return 2; }
    Spec S = readspec(argv[1]);
    R::setDefaultPrecision(S.n("prec")); ORDER = S.n("order"); TOL = S.d("tol");
    MNC[0] = Q("4"); MNC[1] = Q("-1/3"); MNC[2] = S.q("beta"); MNC[3] = Q("0.93528150456799871854"); MNC[4] = Q("12.972532035607280691");
    capd::MpIMap f(mn_vf, 4, 4, 5); for (int i = 0; i < 5; ++i) f.setParameter(i, MNC[i]);
    std::printf("RUN first_return spec %s beta %s prec %d order %d tol %.1e\n", argv[1], S.v("beta")[0].c_str(), (int)R::getDefaultPrecision(), ORDER, TOL); std::fflush(stdout);
    int rc = run(f, S); std::printf("RC %d total wall %.1f s\n", rc, now() - T0); return rc;
  } catch (std::exception& e) { std::printf("ERROR %s\n", e.what()); return 1; }
}
