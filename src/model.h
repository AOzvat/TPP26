#pragma once
#include "common.h"

void initEnsemble(const double noiseS0[], const double noiseK[], const double noiseMP[],
                  double initial[], double K[], double mP_values[]);
void spinUp(const double initial[], const double mP_values[], const double K[],
            const double PE[], double warm_initial[]);
void runModel(const double start[], const double mP_values[], const double K[],
              const double PE[], double out[][N_ENS]);
void makeSyntheticTruth(const double PE[], double S_obs[]);
void makeObservations(const double S_obs[], double noise_dY[][N_ENS], double y[][N_ENS]);