#pragma once
#include "common.h"
double meanOf(const double v[], int n);
double variance(const double v[], int n);               // sample variance (n-1)
void meanAndSpread(double ens[][N_ENS], double mean_out[], double spread_out[]);