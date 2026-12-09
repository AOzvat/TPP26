// assim.cpp
#include "da.h"
#include "stats.h"

void runEnKF(const double warm_initial[], const double mP_values[], const double K[],
             const double PE[], double y[][N_ENS], double upd[][N_ENS]) {
  for (int i = 0; i < N_STEPS; i++) {

    // 1) forecast
    double prediction[N_ENS];
    for (int j = 0; j < N_ENS; j++) {
      double S_prev = (i == 0) ? warm_initial[j] : upd[i - 1][j];
      prediction[j] = (S_prev + mP_values[j] * PE[i % N_PE]) / (1 + K[j]);
    }

    // 2) Kalman gain
    double covar = variance(prediction, N_ENS);   // forecast variance
    double R     = variance(y[i], N_ENS);         // observation variance
    double kalman = (covar + R > 0) ? covar / (covar + R) : 0;

    // 3) update
    for (int j = 0; j < N_ENS; j++)
      upd[i][j] = prediction[j] + kalman * (y[i][j] - prediction[j]);
  }
}