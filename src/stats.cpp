#include "stats.h"
#include <cmath>

double meanOf(const double v[], int n) {
  double sum = 0;
  for (int j = 0; j < n; j++) sum += v[j];
  return sum / n;
}

double variance(const double v[], int n) {
  double m = meanOf(v, n);
  double sumSq = 0;
  for (int j = 0; j < n; j++) sumSq += (v[j] - m) * (v[j] - m);
  return sumSq / (n - 1);
}

void meanAndSpread(double ens[][N_ENS], double mean_out[], double spread_out[]) {
  for (int i = 0; i < N_STEPS; i++) {
    mean_out[i]   = meanOf(ens[i], N_ENS);
    spread_out[i] = sqrt(variance(ens[i], N_ENS));
  }
}