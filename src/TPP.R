setwd("C:/C++/TPP/TPP")

#Read values
K <- 0.8 #need to make it right like 0.01 + 0.98 * coef
noise_K <- read.csv("noise_K.csv", header = FALSE)
noise_mP <- read.csv("noise_mP.csv", header = FALSE)
noise_S0 <- read.csv("noise_S0_ens.csv", header = FALSE)
PE <- read.csv("P-ET.csv", header = FALSE)
ensemble <- read.csv("matrix.csv", header = FALSE)
results <- read.csv("results.csv")

# Check dimensions
dim(noise_K)
dim(noise_mP)
dim(noise_S0)
dim(PE)
dim(ensemble)
head(results)


# 1. P-E
PE_values <- as.numeric(PE[[1]])
mP_values <- as.numeric(noise_mP[1, ])

input_matrix <- outer(PE_values, mP_values, "*")
matplot(1:50, input_matrix,
        type = "l", lty = 1,
        col = rgb(0, 0, 1, 0.25),
        main = "mP * (P-E)",
        xlab = "Time step", ylab = "value")

lines(1:50, rowMeans(input_matrix), col = "red", lwd = 3)
legend("topright",
       legend = c("Ensemble members", "Mean"),
       col = c("blue", "red"),
       lty = 1,
       lwd = c(1, 3))

# 2. Storage S
ensemble_matrix <- as.matrix(ensemble)
time <- 0:50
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
K_values <- as.numeric(noise_K[1, ])
S_previous <- ensemble[1:50, ]
runoff_matrix <- sweep(S_previous, 2, K_values, "*") * K

matplot(1:50, runoff_matrix,
        type = "l", lty = 1,
        col = rgb(0, 0, 1, 0.25),
        main = "Runoff K * S",
        xlab = "Time step", ylab = "R")

lines(1:50, rowMeans(runoff_matrix), col = "red", lwd = 3)
legend("topright",
       legend = c("Ensemble members", "Mean"),
       col = c("blue", "red"),
       lty = 1,
       lwd = c(1, 3))