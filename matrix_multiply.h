#ifndef MATRIX_MULTIPLY_H
#define MATRIX_MULTIPLY_H

#include <vector>
#include <chrono>
#include <string>

class MatrixMultiplier {
public:
    // Sequential matrix multiplication: C = A * B
    static std::vector<std::vector<double>> sequentialMultiply(
        const std::vector<std::vector<double>>& A,
        const std::vector<std::vector<double>>& B);

    // Parallel matrix multiplication using std::thread
    static std::vector<std::vector<double>> parallelThreadMultiply(
        const std::vector<std::vector<double>>& A,
        const std::vector<std::vector<double>>& B,
        int numThreads = 4);

    // Parallel matrix multiplication using OpenMP
    static std::vector<std::vector<double>> parallelOpenMPMultiply(
        const std::vector<std::vector<double>>& A,
        const std::vector<std::vector<double>>& B);

    // Benchmark function that measures execution time
    static std::pair<std::vector<std::vector<double>>, double> benchmark(
        const std::vector<std::vector<double>>& A,
        const std::vector<std::vector<double>>& B,
        const std::string& method,
        int numThreads = 1);

    // Verify that two matrices are equal (within floating point tolerance)
    static bool verify(
        const std::vector<std::vector<double>>& C1,
        const std::vector<std::vector<double>>& C2,
        double tolerance = 1e-6);

    // Helper function to create a random matrix
    static std::vector<std::vector<double>> generateRandomMatrix(int n, double min = 0.0, double max = 1.0);

    // Helper function to print matrix (for small matrices only)
    static void printMatrix(const std::vector<std::vector<double>>& matrix, int maxSize = 8);

private:
    // Helper function for thread-based multiplication
    static void multiplyRange(
        const std::vector<std::vector<double>>& A,
        const std::vector<std::vector<double>>& B,
        std::vector<std::vector<double>>& C,
        int startRow,
        int endRow);
};

#endif // MATRIX_MULTIPLY_H
