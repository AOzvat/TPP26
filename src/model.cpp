#include "model.h"

void initEnsemble(const double noiseS0[], const double noiseK[], const double noiseMP[],
                  double initial[], double K[], double mP_values[]) {
  for (int j = 0; j < N_ENS; j++) {
    initial[j]   = 2.0 + 6.0 * noiseS0[j];
    K[j]         = 0.01 + noiseK[j] * 0.98;
    mP_values[j] = 0.8 + 0.4 * noiseMP[j];
  }
}

// run one full year so the ensemble "forgets" the random start
void spinUp(const double initial[], const double mP_values[], const double K[],
            const double PE[], double warm_initial[]) {
  for (int j = 0; j < N_ENS; j++) warm_initial[j] = initial[j];

  for (int i = 0; i < N_PE; i++)
    for (int j = 0; j < N_ENS; j++)
      warm_initial[j] = (warm_initial[j] + mP_values[j] * PE[i]) / (1 + K[j]);
}

// used for BOTH ensemble (start = initial) and ensemble_warm (start = warm_initial)
void runModel(const double start[], const double mP_values[], const double K[],
              const double PE[], double out[][N_ENS]) {
  for (int i = 0; i < N_STEPS; i++) {
    double net_value = PE[i % N_PE];
    for (int j = 0; j < N_ENS; j++) {
      double S = (i == 0) ? start[j] : out[i - 1][j];
      out[i][j] = (S + mP_values[j] * net_value) / (1 + K[j]);
    }
  }
}

void makeSyntheticTruth(const double PE[], double S_obs[]) {
  double S = 8.0;
  for (int i = 0; i < N_STEPS; i++) {
    S = (S + PE[i % N_PE]) / (1 + 0.2);
    S_obs[i] = S;
  }
}

void makeObservations(const double S_obs[], double noise_dY[][N_ENS], double y[][N_ENS]) {
  for (int i = 0; i < N_STEPS; i++)
    for (int j = 0; j < N_ENS; j++)
      y[i][j] = S_obs[i] + S_obs[i] * 0.3 * noise_dY[i][j];
}