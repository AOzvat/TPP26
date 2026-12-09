#include <fstream>
#include <iostream>

#include "common.h"
#include "io.h"
#include "model.h"
#include "da.h"
#include "stats.h"

using namespace std;

int main() {
  cout << "START" << endl;

  // check that input files are visible from here
  const char *files[] = {"data/P-ET.csv", "data/noise_K.csv", "data/noise_mP.csv","data/noise_S0_ens.csv", "data/noise_dY.csv"};
  for (const char *f : files) {
    ifstream test(f);
    cout << f << (test.is_open() ? "  OK" : "  NOT FOUND") << endl;
  }

  // ---- 1. load ----
  cout << "[1] loading inputs..." << endl;
  double noiseS0[N_ENS], noiseK[N_ENS], noiseMP[N_ENS];
  double PE[N_PE];
  double noise_dY[N_STEPS][N_ENS];
  if (!loadInputs(noiseS0, noiseK, noiseMP, PE, noise_dY)) {
    cout << "[1] FAILED" << endl;
    return 1;
  }
  cout << "[1] done" << endl;

  // ---- 2. ensemble + model ----
  cout << "[2] model..." << endl;
  double initial[N_ENS], warm_initial[N_ENS], K[N_ENS], mP_values[N_ENS];
  initEnsemble(noiseS0, noiseK, noiseMP, initial, K, mP_values);
  spinUp(initial, mP_values, K, PE, warm_initial);

  /*  for (int i = 0; i < N_ENS; i++) {
      cout << initial[i] << " ";
    }
    cout << endl;
    cout << endl;
    for (int i = 0; i < N_ENS; i++) {
      cout << warm_initial[i] << " ";
    }
    cout << endl;
  */
  
  double ensemble[N_STEPS][N_ENS], ensemble_warm[N_STEPS][N_ENS];
  runModel(initial,      mP_values, K, PE, ensemble);
  runModel(warm_initial, mP_values, K, PE, ensemble_warm);
  cout << "[2] done, ensemble[0][0] = " << ensemble[0][0] << endl;

  // ---- 3. synthetic truth + observations ----
  cout << "[3] observations..." << endl;
  double S_obs[N_STEPS], y[N_STEPS][N_ENS];
  makeSyntheticTruth(PE, S_obs);
  makeObservations(S_obs, noise_dY, y);
  cout << "[3] done, S_obs[0] = " << S_obs[0] << endl;

  // ---- 4. assimilation ----
  cout << "[4] EnKF..." << endl;
  double upd[N_STEPS][N_ENS];
  runEnKF(warm_initial, mP_values, K, PE, y, upd);
  cout << "[4] done, upd[0][0] = " << upd[0][0] << endl;

  // ---- 5. statistics ----
  cout << "[5] statistics..." << endl;
  double mean[N_STEPS], spread[N_STEPS], mean_upd[N_STEPS], spread_upd[N_STEPS];
  meanAndSpread(ensemble, mean, spread);
  meanAndSpread(upd, mean_upd, spread_upd);
  cout << "[5] done" << endl;

  // ---- 6. output ----
  cout << "[6] writing..." << endl;
  printTable(mean, spread);
  writeMeanSpread("evals/results.csv", mean, spread);
  writeMeanSpread("evals/results_upd.csv", mean_upd, spread_upd);
  writeMatrix("evals/matrix.csv", ensemble);
  writeMatrix("evals/matrix_upd.csv", upd);
  writeMatrix("evals/matrix_warm.csv", ensemble_warm);
  writeMatrix("evals/obs.csv", y);
  writeSynthetic("evals/synthetic.csv", S_obs);
  cout << "[6] done" << endl;

  cout << "FINISHED" << endl;
  return 0;
}