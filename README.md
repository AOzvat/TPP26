# TPP26: Ensemble Hydrological Model with Data Assimilation (EnKF)

Team project in C++ with post-processing in R. A simple single-bucket storage model is run as a 30-member ensemble, then the ensemble is corrected against synthetic observations using an Ensemble Kalman Filter.

## Model

A single storage `S` with an implicit time scheme:

```
S[t] = (S[t-1] + mP * PE[t]) / (1 + K)
```

- `PE[t]` - input signal P-ET (precipitation minus evapotranspiration), 24 values (two seasonal cycles of 12 steps)
- `mP` - input multiplier (ensemble member parameter)
- `K` - runoff coefficient (ensemble member parameter)
- runoff is computed as `R = K * S` (plotted in the R script)

### Ensemble (N_ENS = 30)

Each member's parameters are derived from random numbers stored in `data/*.csv`:

| Quantity | Formula |
|---|---|
| initial state `S0` | `2.0 + 6.0 * noise_S0` |
| coefficient `K` | `0.01 + 0.98 * noise_K` |
| multiplier `mP` | `0.8 + 0.4 * noise_mP` |

Took from One Bucket Model Book from Table 1.1

### Three runs

1. **Free run** (`ensemble`): starts from `S0`, 24 steps, no correction.
2. **Warm-up** (`ensemble_warm`): first `N_WARMUP` warm-up steps (one seasonal cycle, 12 steps, by default) so the ensemble "forgets" the random start. The main run then starts from the post-warm-up state. The warm-up is computed inside the program and is not read from a CSV.
3. **Corrected** (`upd`): EnKF, starting from the same post-warm-up state.

### Synthetic truth and observations

- True state: `S = 8`, `K = 0.2`, `mP = 1`, same scheme as the model (`makeSyntheticTruth`).
- Observations for each ensemble member: `y = S_obs + 0.1 * S_obs * noise_dY` (10 % multiplicative noise, perturbed observations).

### Assimilation (EnKF, scalar case)

For each step `i`:

1. **Forecast**: every member advances one model step from its previous corrected state.
2. **Kalman gain**: `G = P / (P + R)`, where `P` is the sample variance of the forecast across the ensemble and `R` is the sample variance of the perturbed observations `y[i]`.
3. **Update**: `S_upd = S_prev + G * (y - S_prev)`.

Only the state `S` is estimated. The parameters `K` and `mP` stay fixed.

## Project structure

```
TPP26/
├── data/                 input data (read-only)
│   ├── P-ET.csv          24 P-ET values
│   ├── noise_S0_ens.csv  initial-state noise (30 values)
│   ├── noise_K.csv       K noise (30 values)
│   ├── noise_mP.csv      mP noise (30 values)
│   └── noise_dY.csv      observation noise (24 x 30)
├── evals/                program output
├── src/
│   ├── main.cpp          pipeline, steps 1-6
│   ├── common.h          constants (N_ENS, N_PE, N_STEPS, N_WARMUP)
│   ├── io.cpp / io.h     input loading, result writing
│   ├── model.cpp / .h    initialization, warm-up, model, synthetic data
│   ├── da.cpp / da.h     EnKF
│   ├── stats.cpp / .h    mean, variance, ensemble mean/spread
│   └── TPP.R             plots of the results
└── tests/
```

## Build and run

File paths in the code are relative (`data/...`, `evals/...`), so **the program must be run from the project root**.

```bash
# from the TPP26 root
clang++ -std=c++17 -g src/main.cpp src/io.cpp src/da.cpp src/model.cpp src/stats.cpp -o src/result
./src/result
```

Use `clang++` (or `g++`) to compile

The program runs these steps: load inputs, ensemble and model, synthetic observations, EnKF, statistics, write files. A mean/spread table for the free run is printed to the console.

## Output files (`evals/`)

| File | Contents |
|---|---|
| `matrix.csv` | free-run `S`, 24 x 30, no header |
| `matrix_warm.csv` | `S` after warm-up, 24 x 30 |
| `matrix_upd.csv` | `S` after EnKF, 24 x 30 |
| `obs.csv` | observations `y`, 24 x 30 |
| `results.csv` | `time,mean,spread` for the free run |
| `results_upd.csv` | `time,mean,spread` for the corrected ensemble |
| `synthetic.csv` | `time,S_obs` - synthetic truth |

In the matrices, rows are time steps (0-23) and columns are ensemble members. Values are written with two decimal places.

## Plots (R)

`src/TPP.R` reads files from `evals/` and `data/` via `../...` paths, so the R working directory must be `src/`:

```r
setwd("path/to/TPP26/src")
source("TPP.R")
```

The script plots:

- the input `mP * (P-E)`
- `S` for free run, warm-up and corrected
- runoff `K * S` for the free run
- observations
- comparison of means: warm, corrected, observations
- a three-panel window (corrected, warm, observations)

Thin blue lines are ensemble members; the thick red line is the ensemble mean.

## Notes

- If `PE[12..23]` repeats `PE[0..11]`, the warm-up over the first 12 values is naturally continued by the main run.
- `spinUp`, `runModel` and `runEnKF` use the same model formula, so if the model changes, update all of them (and `makeSyntheticTruth`).
