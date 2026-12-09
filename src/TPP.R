getwd()
setwd("C:/Users/Yaroslav/Desktop/TPP26/TPP26/src")

#Read values
noise_K <- read.csv("../data/noise_K.csv", header = FALSE)
noise_mP <- read.csv("../data/noise_mP.csv", header = FALSE)
noise_S0 <- read.csv("../data/noise_S0_ens.csv", header = FALSE)
PE <- read.csv("../data/P-ET.csv", header = FALSE)
ensemble <- read.csv("../evals/matrix.csv", header = FALSE)
ensemble_upd <- read.csv("../evals/matrix_upd.csv", header = FALSE)
obs <- read.csv("../evals/obs.csv", header = FALSE)


# Check dimensions
dim(noise_K)
dim(noise_mP)
dim(noise_S0)
dim(PE)
dim(ensemble)


# 1. P-E
PE_values <- rep(as.numeric(PE[[1]])[1:12], 2)      # repeat the first 12 values
mP_values <- 0.8 + 0.4 * as.numeric(noise_mP[1, ])

input_matrix <- outer(PE_values, mP_values, "*")
matplot(1:24, input_matrix,
        type = "l", lty = 1,
        col = rgb(0, 0, 1, 0.25),
        main = "mP * (P-E)",
        xlab = "Time step", ylab = "value")

lines(1:24, rowMeans(input_matrix), col = "red", lwd = 3)
legend("topright",
       legend = c("Ensemble members", "Mean"),
       col = c("blue", "red"),
       lty = 1,
       lwd = c(1, 3))


# 2. Storage S
ensemble_matrix <- as.matrix(ensemble)
time <- 1:24
mean_S <- rowMeans(ensemble_matrix)

matplot(time, ensemble_matrix,
        type = "l",
        lty = 1,
        col = rgb(0, 0, 1, 0.25),
        main = "Storage S - Ensemble",
        xlab = "Time step",
        ylab = "Storage S")

lines(time, mean_S,
      col = "red",
      lwd = 3)

legend("topright",
       legend = c("Ensemble members", "Mean"),
       col = c("blue", "red"),
       lty = 1,
       lwd = c(1, 3))


# 3. Runoff R
K_values <- 0.01 + 0.98 * as.numeric(noise_K[1, ])
S_now <- ensemble_matrix
runoff_matrix <- sweep(S_now, 2, K_values, "*")

matplot(1:24, runoff_matrix,
        type = "l", lty = 1,
        col = rgb(0, 0, 1, 0.25),
        main = "Runoff K * S",
        xlab = "Time step", ylab = "R")

lines(1:24, rowMeans(runoff_matrix), col = "red", lwd = 3)
legend("topright",
       legend = c("Ensemble members", "Mean"),
       col = c("blue", "red"),
       lty = 1,
       lwd = c(1, 3))


# 4. Storage Ssetwd(getwd())

#Read values
noise_K <- read.csv("../data/noise_K.csv", header = FALSE)
noise_mP <- read.csv("../data/noise_mP.csv", header = FALSE)
noise_S0 <- read.csv("../data/noise_S0_ens.csv", header = FALSE)
PE <- read.csv("../data/P-ET.csv", header = FALSE)
ensemble <- read.csv("../evals/matrix.csv", header = FALSE)

ensemble_upd <- read.csv("../evals/matrix_upd.csv", header = FALSE)


# Check dimensions
dim(noise_K)
dim(noise_mP)
dim(noise_S0)
dim(PE)
dim(ensemble)
dim(ensemble_upd)

graphics.off()



# 1. P-E
PE_values <- as.numeric(PE[[1]])[1:23]
mP_values <- as.numeric(noise_mP[1, ])

input_matrix <- outer(PE_values, mP_values, "*")
matplot(1:23, input_matrix,
        type = "l", lty = 1,
        col = rgb(0, 0, 1, 0.25),
        main = "mP * (P-E)",
        xlab = "Time step", ylab = "value")

lines(1:23, rowMeans(input_matrix), col = "red", lwd = 3)
legend("topright",
       legend = c("Ensemble members", "Mean"),
       col = c("blue", "red"),
       lty = 1,
       lwd = c(1, 3))

# 2. Storage S
ensemble_matrix <- as.matrix(ensemble)
time <- 0:23
mean_S <- rowMeans(ensemble_matrix)

matplot(time, ensemble_matrix,
        type = "l",
        lty = 1,
        col = rgb(0, 0, 1, 0.25),
        main = "Storage S - free run",
        xlab = "Time step",
        ylab = "Storage S")

lines(time, mean_S,
      col = "red",
      lwd = 3)

legend("topright",
       legend = c("Ensemble members", "Mean"),
       col = c("blue", "red"),
       lty = 1,
       lwd = c(1, 3))


# 3. Runoff R
K_values <- 0.01 + 0.98 * as.numeric(noise_K[1, ])
S_now <- ensemble_matrix[2:24, ]
runoff_matrix <- sweep(S_now, 2, K_values, "*")

matplot(1:23, runoff_matrix,
        type = "l", lty = 1,
        col = rgb(0, 0, 1, 0.25),
        main = "Runoff K * S - free run",
        xlab = "Time step", ylab = "R")

lines(1:23, rowMeans(runoff_matrix), col = "red", lwd = 3)
legend("topright",
       legend = c("Ensemble members", "Mean"),
       col = c("blue", "red"),
       lty = 1,
       lwd = c(1, 3))


# 4. Storage S_upd
ensemble_matrix_upd <- as.matrix(ensemble_upd)
time <- 0:23
mean_S_upd <- rowMeans(ensemble_matrix_upd)

matplot(time, ensemble_matrix_upd,
        type = "l",
        lty = 1,
        col = rgb(0, 0, 1, 0.25),
        main = "Storage S - corrected",
        xlab = "Time step",
        ylab = "Storage S")

lines(time, mean_S_upd,
      col = "red",
      lwd = 3)

legend("topright",
       legend = c("Ensemble members", "Mean"),
       col = c("blue", "red"),
       lty = 1,
       lwd = c(1, 3))


# 5. Runoff R_upd
K_values <- 0.01 + 0.98 * as.numeric(noise_K[1, ])
S_now_upd <- ensemble_matrix_upd[2:24, ]
runoff_matrix_upd <- sweep(S_now_upd, 2, K_values, "*")

matplot(1:23, runoff_matrix_upd,
        type = "l", lty = 1,
        col = rgb(0, 0, 1, 0.25),
        main = "Runoff K * S - corrected",
        xlab = "Time step", ylab = "R")

lines(1:23, rowMeans(runoff_matrix_upd), col = "red", lwd = 3)
legend("topright",
       legend = c("Ensemble members", "Mean"),
       col = c("blue", "red"),
       lty = 1,
       lwd = c(1, 3))





obs_matrix <- as.matrix(obs)
time <- 0:23
mean_S <- rowMeans(obs_matrix)

matplot(time, obs_matrix,
        type = "l",
        lty = 1,
        col = rgb(0, 0, 1, 0.25),
        main = "Obs",
        xlab = "Time step",
        ylab = "y")

lines(time, mean_S,
      col = "red",
      lwd = 3)

legend("topright",
       legend = c("Observations", "Mean"),
       col = c("blue", "red"),
       lty = 1,
       lwd = c(1, 3))

# Comparison of Storage S and observations

time <- 1:24

mean_S <- rowMeans(ensemble_matrix)
mean_S_upd <- rowMeans(ensemble_matrix_upd)
mean_Y <- rowMeans(obs_matrix)

comparison <- cbind(mean_S, mean_S_upd, mean_Y)

matplot(time, comparison,
        type = "l",
        lty = 1,
        lwd = 2,
        col = c("blue", "red", "green4"),
        main = "Storage S - Comparison",
        xlab = "Time step",
        ylab = "Storage S")

legend("topright",
       legend = c("Free run", "Corrected", "Observations"),
       col = c("blue", "red", "green4"),
       lty = 1,
       lwd = 2)
