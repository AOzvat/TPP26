// da.h
#pragma once
#include "common.h"

void runEnKF(const double warm_initial[], const double mP_values[], const double K[],
             const double PE[], double y[][N_ENS], double upd[][N_ENS]);