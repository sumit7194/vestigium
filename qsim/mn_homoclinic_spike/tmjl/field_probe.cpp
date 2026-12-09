// T5 check (ROUTE3_T_TESTS_PREREG.md): the C++ field at 3 lifted points, 17 digits, for comparison with mn_field.jl.
#include <cmath>
#include <cstdio>
inline double mn_exp(double a) { return std::exp(a); }
using std::sqrt;
#include "gen/mn_field.h"
int main() {
  double P[3][3] = {{3.1548990329323012, 0.358795768709061, 0.005}, {3.184616108349659822926446968159246595248, 0.353986734122492114495510576960756390386, 0.03}, {2.75, 0, 0}};
  for (auto& u : P) { double c[5] = {4, -1.0 / 3, u[2], 0.93528150456799871854, 12.972532035607280691}, xy[2] = {u[0], 0}, g[3]; mn_lift<double>(xy, g, c);
    double z[5] = {u[0], 0, u[1], std::sqrt((-1 - g[0] * u[1] * u[1] - 2 * g[2]) / g[1]), u[2]}, f[4]; mn_field<double>(z, f, c);
    std::printf("PT %.17g %.17g %.17g %.17g %.17g F %.17g %.17g %.17g %.17g\n", z[0], z[1], z[2], z[3], z[4], f[0], f[1], f[2], f[3]); }
}
