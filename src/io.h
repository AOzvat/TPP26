// io.h
#pragma once
#include <fstream>
#include <string>
#include "common.h"

bool readValue(std::ifstream &file, double &value);

bool loadInputs(double noiseS0[], double noiseK[], double noiseMP[],
                double PE[], double noise_dY[][N_ENS]);

void printTable(const double mean[], const double spread[]);
void writeMeanSpread(const std::string &path, const double mean[], const double spread[]);
void writeMatrix(const std::string &path, double m[][N_ENS]);
void writeSynthetic(const std::string &path, const double S_obs[]);