#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
using namespace std;

bool readValue(ifstream &file, double &value) {
  if(!(file >> value)){
    return false;
  }

  if (file.peek() == ',') {
    file.ignore();
  }
  
  return true;
}

int main() {
  ifstream net("../data/P-ET.csv");
  ifstream coef("../data/noise_K.csv");
  ifstream mP("../data/noise_mP.csv");
  ifstream S0("../data/noise_S0_ens.csv");
  ifstream noise_dY("../data/noise_dY.csv");

  if (!net.is_open() || !coef.is_open() || !mP.is_open() || !S0.is_open() || !noise_dY.is_open()) {
    std::cout << "Error opening file!" << endl;
    return 1;
  }

  const int size = 30;
  double ensemble[24][30];
  double ensemble_warm[24][30]; 
  double upd[24][30];

  double initial[30], warm_initial[30];
  double K[30], mP_values[30];
  double PE[12];

  for(int j = 0; j < size; j++){
    double noiseS0, coef_value, mP_value;

    if(!readValue(S0, noiseS0) || !readValue(coef, coef_value) || !readValue(mP, mP_value)) {
      std::cout << "Error reading ensemble inputs!" << endl;
      return 1;
    }

    initial[j] = 2.0 + 6.0 * noiseS0;
    K[j] = 0.01 + coef_value * 0.98;
    mP_values[j] = 0.7 + 0.6 * mP_value;
    warm_initial[j] = initial[j];
  }

  for(int i = 0; i < 12; i++){
    if(!(net >> PE[i])){
      std::cout << "Not enough P-E values!" << endl;
      return 1;
    }
  }


  for(int i = 0; i < 12; i++){
    for(int j = 0; j < size; j++){
      warm_initial[j] = (warm_initial[j] + mP_values[j] * PE[i]) / (1 + K[j]);
    }
  }

  

  for (int i = 0; i < 24; i++) {
    double net_value = PE[i % 12];

    for(int j = 0; j < size; j++) {

      double S = (i == 0) ? initial[j] : ensemble[i - 1][j];
      double S_warm = (i == 0) ? warm_initial[j] : ensemble_warm[i - 1][j];
      
      ensemble[i][j] = (S + mP_values[j] * net_value) / (1 + K[j]);
      ensemble_warm[i][j] = (S_warm + mP_values[j] * net_value) / (1 + K[j]);
    }
  }

  double S_obs[24];
  double S = 8.0;
  for (int i = 0; i < 24; i++) {
    S = (S + PE[i % 12]) / (1 + 0.2);
    S_obs[i] = S;
  }

  double y[24][30];
  for(int i = 0; i < 24; i++) {
    for(int j = 0; j < size; j++) {
      double dY;
      if (!readValue(noise_dY, dY)) {
        std::cout << "Error reading noise_dY!" << endl;
        return 1;
      }

      y[i][j] = S_obs[i] + S_obs[i] * 0.3 * dY;

    }
  }

  double covar[24];
  double R[24];
  double kalman[24];
  for(int i = 0; i < 24; i++) {
    double prediction[30];
    double sum = 0;
    for (int j = 0; j < size; j++) {
      double S_prev = (i == 0) ? warm_initial[j] : upd[i - 1][j];
      prediction[j] = (S_prev + mP_values[j] * PE[i % 12]) / (1 + K[j]);
      sum += prediction[j];
    }

    double mean_pred = sum / size;

    double sumSq = 0;

    for(int j = 0; j < size; j++) {
      double diff = prediction[j] - mean_pred;
      sumSq += diff * diff;
    }

    covar[i] = sumSq / (size - 1);

    double sumY = 0;

    for(int j = 0; j < size; j++) {
      sumY += y[i][j];
    }

    double meanY = sumY / size;

    double sumSqY = 0;

    for(int j = 0; j < size; j++) {
      double diff = y[i][j] - meanY;
      sumSqY += diff * diff;
    }

    R[i] = sumSqY / (size - 1);
    kalman[i] = (covar[i] + R[i] > 0) ? covar[i] / (covar[i] + R[i]) : 0;

    for(int j = 0; j < size; j++) {
      upd[i][j] = prediction[j] + kalman[i] * (y[i][j] - prediction[j]);
    }
  }


  double mean[24]; 
  double spread[24];
  for(int i = 0; i < 24; i++) {
    double sum = 0;
    for (int j = 0; j < size; j++) {
      sum += ensemble[i][j];
    }
    mean[i] = sum / size;
    double sumSq = 0;
    for (int j = 0; j < size; j++) {
      double diff = ensemble[i][j] - mean[i];
      sumSq += diff * diff;
    }
    spread[i] = sqrt(sumSq / (size - 1));
  }

  double mean_upd[24];
  for(int i = 0; i <= 23; i++) {
    double sum = 0;
    for (int j = 0; j < size; j++) {
      sum += upd[i][j];
    }
    mean_upd[i] = sum / size;
  }

  double spread_upd[24];
  double covar_upd[24];
  for(int i = 0; i <= 23; i++) {
    double sumSq = 0;
    for (int j = 0; j < size; j++) {
      double diff_upd = upd[i][j] - mean_upd[i];
      sumSq += diff_upd * diff_upd;
    }
    covar_upd[i] = sumSq / (size - 1);
    spread_upd[i] = sqrt(sumSq / (size - 1));
  }



  std::cout << fixed << setprecision(3);
  std::cout << setw(3) << "i" << setw(9) << "mean" << setw(9) << "spread" << endl;
  for(int i = 0; i <= 23; i++) {
    std::cout << setw(3) << i + 1 << setw(9) << mean[i] << setw(9) << spread[i]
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

  ofstream matrix_warm("../evals/matrix_warm.csv");
  for (int i = 0; i < 24; i++) {
    for (int j = 0; j < size; j++) {
      matrix_warm << fixed << setprecision(2) << ensemble_warm[i][j];
      if (j < size - 1)
        matrix_warm << ",";
    }
    matrix_warm << endl;
  }
  matrix_warm.close();

  ofstream synthetic("../evals/synthetic.csv");
  synthetic << "time,S_obs\n";
  for (int i = 0; i < 24; i++) {
    synthetic << i + 1 << "," << fixed << setprecision(6) << S_obs[i] << endl;
  }
  synthetic.close();

  return 0;
}