#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
using namespace std;

double readValue(ifstream &file) {
  double value;
  file >> value;

  if (file.peek() == ',') {
    file.ignore();
  }

  return value;
}

int main() {
  ifstream net("../data/P-ET.csv");
  ifstream coef("../data/noise_K.csv");
  ifstream mP("../data/noise_mP.csv");
  ifstream S0("../data/noise_S0_ens.csv");
  ifstream noise_dY("../data/noise_dY.csv");

  if (!net.is_open() || !coef.is_open() || !mP.is_open() || !S0.is_open() || !noise_dY.is_open()) {
    cout << "Error opening file!" << endl;
    return 1;
  }

  double ensemble[24][30];
  int j = 0;

  while (S0) {
    double noiseS0 = readValue(S0);
    ensemble[0][j] = 2.0 + 6.0 * noiseS0;
    j++;
  }

  int size = j;

  double net_value;

  for (int i = 1; i <= 23; i++) {

    if (!(net >> net_value)) {
      cout << "Not enough P-E values!" << endl;
      return 1;
    }
    j = 0;

    while (j < size) {
      double coef_value = readValue(coef);
      double mP_value = readValue(mP);

      double K = 0.01 + coef_value * 0.98;

      ensemble[i][j] = (ensemble[i - 1][j] + mP_value * net_value) / (1 + K);

      j++;
    }
    coef.clear();
    coef.seekg(0);
    mP.clear();
    mP.seekg(0);
  }

  double mean[24];
  for (int i = 0; i <= 23; i++) {
    double sum = 0;
    for (int j = 0; j < size; j++) {
      sum += ensemble[i][j];
    }
    mean[i] = sum / size;
  }

  double y[24][30];
  for (int i = 0; i < 24; i++){
    j = 0;
    while (j < size) {
      double dY = readValue(noise_dY);

      y[i][j] = mean[i] + 0.3 * dY;
      j++;
    }

    noise_dY.clear();
    noise_dY.seekg(0);
  }

  double spread[24];
  double covar[24];
  for (int i = 0; i <= 23; i++) {
    double sumSq = 0;
    for (int j = 0; j < size; j++) {
      double diff = ensemble[i][j] - mean[i];
      sumSq += diff * diff;
    }
    covar[i] = sumSq / (size - 1);
    spread[i] = sqrt(sumSq / (size - 1));
  }

  double R[24]; 		// Sum(yy)
  for (int i = 0; i <= 23; i++) {
    double sumY = 0;
    for (int j = 0; j < size; j++) {
      sumY += y[i][j];
    }
    double meanY = sumY / size;

    double sumSqY = 0;
    for (int j = 0; j < size; j++) {
      double diff = y[i][j] - meanY;
      sumSqY += diff * diff;
    }
    R[i] = sumSqY / (size - 1);
  }

  double kalman[24];
  for (int i = 0; i < 24; i++) {
    kalman[i] = covar[i] / (covar[i] + R[i]);
  }

  double upd[24][size];
  for (int i = 0; i < 24; i++) {
    for (int j = 0; j < size; j++) {
      upd[i][j] = ensemble[i][j] + kalman[i] * (y[i][j]-ensemble[i][j]);
    }
  }

  double mean_upd[24];
  for (int i = 0; i <= 23; i++) {
    double sum = 0;
    for (int j = 0; j < size; j++) {
      sum += upd[i][j];
    }
    mean_upd[i] = sum / size;
  }

  double spread_upd[24];
  double covar_upd[24];
  for (int i = 0; i <= 23; i++) {
    double sumSq = 0;
    for (int j = 0; j < size; j++) {
      double diff_upd = upd[i][j] - mean_upd[i];
      sumSq += diff_upd * diff_upd;
    }
    covar_upd[i] = sumSq / (size - 1);
    spread_upd[i] = sqrt(sumSq / (size - 1));
  }

  cout << fixed << setprecision(3);
  cout << setw(3) << "i" << setw(9) << "mean" << setw(9) << "spread" << endl;
  for (int i = 0; i <= 23; i++) {
    cout << setw(3) << i + 1 << setw(9) << mean[i] << setw(9) << spread[i]
         << endl;
  }

  net.close();
  coef.close();
  mP.close();
  S0.close();
  noise_dY.close();

  ofstream output("../evals/results.csv");
  output << "time,mean,spread\n";

  for (int i = 0; i <= 23; i++) {
    output << i + 1 << "," << fixed << setprecision(6) << mean[i] << ","
           << spread[i] << "\n";
  }
  output.close();

  ofstream output_upd("../evals/results_upd.csv");
  output_upd << "time,mean,spread\n";

  for (int i = 0; i <= 23; i++) {
    output_upd << i + 1 << "," << fixed << setprecision(6) << mean_upd[i] << ","
               << spread_upd[i] << "\n";
  }
  output_upd.close();

  ofstream matrix("../evals/matrix.csv");
  for (int i = 0; i <= 23; i++) {
    for (int j = 0; j < size; j++) {
      matrix << fixed << setprecision(2) << ensemble[i][j];

      if (j < size - 1)
        matrix << ",";
    }
    matrix << endl;
  }
  matrix.close();

  ofstream matrix_upd("../evals/matrix_upd.csv");
  for (int i = 0; i <= 23; i++) {
    for (int j = 0; j < size; j++) {
      matrix_upd << fixed << setprecision(2) << upd[i][j];

      if (j < size - 1)
        matrix_upd << ",";
    }
    matrix_upd << endl;
  }
  matrix_upd.close();
  

  ofstream obs("../evals/obs.csv");
  for (int i = 0; i <= 23; i++) {
    for (int j = 0; j < size; j++) {
      obs << fixed << setprecision(2) << y[i][j];

      if (j < size - 1)
        obs << ",";
    }
    obs << endl;
  }

  obs.close();

  return 0;
}