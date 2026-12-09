// io.cpp
#include "io.h"
#include <iomanip>
#include <iostream>
using namespace std;


bool readValue(ifstream &file, double &value) {
  if (!(file >> value)) return false;
  if (file.peek() == ',') file.ignore();
  return true;
}

bool loadInputs(double noiseS0[], double noiseK[], double noiseMP[],
                double PE[], double noise_dY[][N_ENS]) {
  ifstream net("data/P-ET.csv");
  ifstream coef("data/noise_K.csv");
  ifstream mP("data/noise_mP.csv");
  ifstream S0("data/noise_S0_ens.csv");
  ifstream dY("data/noise_dY.csv");

  if (!net.is_open() || !coef.is_open() || !mP.is_open() || !S0.is_open() || !dY.is_open()) {
    cout << "Error opening file!" << endl;
    return false;
  }

  for (int j = 0; j < N_ENS; j++) {
    if (!readValue(S0, noiseS0[j]) || !readValue(coef, noiseK[j]) || !readValue(mP, noiseMP[j])) {
      cout << "Error reading ensemble inputs!" << endl;
      return false;
    }
  }

  for (int i = 0; i < N_PE; i++) {
    if (!(net >> PE[i])) {
      cout << "Not enough P-E values!" << endl;
      return false;
    }
  }

  for (int i = 0; i < N_STEPS; i++) {
    for (int j = 0; j < N_ENS; j++) {
      if (!readValue(dY, noise_dY[i][j])) {
        cout << "Error reading noise_dY!" << endl;
        return false;
      }
    }
  }

  return true;  // files close automatically when they go out of scope
}

// opens a file for writing and tells us if it failed
static bool openOut(ofstream &out, const string &path) {
  out.open(path);
  if (!out.is_open()) {
    cout << "Cannot write file: " << path << endl;
    return false;
  }
  return true;
}

void printTable(const double mean[], const double spread[]) {
  cout << fixed << setprecision(3);
  cout << setw(3) << "i" << setw(9) << "mean" << setw(9) << "spread" << endl;
  for (int i = 0; i < N_STEPS; i++) {
    cout << setw(3) << i + 1 << setw(9) << mean[i] << setw(9) << spread[i] << endl;
  }
}

void writeMeanSpread(const string &path, const double mean[], const double spread[]) {
  ofstream out;
  if (!openOut(out, path)) return;

  out << "time,mean,spread\n";
  for (int i = 0; i < N_STEPS; i++) {
    out << i + 1 << "," << fixed << setprecision(6) << mean[i] << ","
        << spread[i] << "\n";
  }
  cout << "Written: " << path << endl;
}

void writeMatrix(const string &path, double m[][N_ENS]) {
  ofstream out;
  if (!openOut(out, path)) return;

  for (int i = 0; i < N_STEPS; i++) {
    for (int j = 0; j < N_ENS; j++) {
      out << fixed << setprecision(2) << m[i][j];
      if (j < N_ENS - 1) out << ",";
    }
    out << endl;
  }
  cout << "Written: " << path << endl;
}

void writeSynthetic(const string &path, const double S_obs[]) {
  ofstream out;
  if (!openOut(out, path)) return;

  out << "time,S_obs\n";
  for (int i = 0; i < N_STEPS; i++) {
    out << i + 1 << "," << fixed << setprecision(6) << S_obs[i] << endl;
  }
  cout << "Written: " << path << endl;
}