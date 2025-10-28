#include "matrix_multiply.h"
#include <thread>
#include <random>
#include <iostream>
#include <iomanip>
#include <cmath>

#ifdef _OPENMP
#include <omp.h>
#endif

// Sequential matrix multiplication: C[i][j] = sum(A[i][k] * B[k][j])
std::vector<std::vector<double>> MatrixMultiplier::sequentialMultiply(
    const std::vector<std::vector<double>>& A,
    const std::vector<std::vector<double>>& B) {
    
    int n = A.size();
    std::vector<std::vector<double>> C(n, std::vector<double>(n, 0.0));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < n; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    
    return C;
}

// Parallel matrix multiplication using std::thread
// Divides rows among threads
std::vector<std::vector<double>> MatrixMultiplier::parallelThreadMultiply(
    const std::vector<std::vector<double>>& A,
    const std::vector<std::vector<double>>& B,
    int numThreads) {
    
    int n = A.size();
    std::vector<std::vector<double>> C(n, std::vector<double>(n, 0.0));
    
    // Limit threads to available cores
    int availableThreads = std::thread::hardware_concurrency();
    numThreads = std::min(numThreads, availableThreads);
    
    int rowsPerThread = n / numThreads;
    std::vector<std::thread> threads;
    
    // Launch threads
    for (int t = 0; t < numThreads; t++) {
        int startRow = t * rowsPerThread;
        int endRow = (t == numThreads - 1) ? n : (t + 1) * rowsPerThread;
        
        threads.emplace_back([&, startRow, endRow]() {
            multiplyRange(A, B, C, startRow, endRow);
        });
    }
    
    // Wait for all threads to complete
    for (auto& thread : threads) {
        thread.join();
    }
    
    return C;
}

// Helper function for thread-based multiplication
void MatrixMultiplier::multiplyRange(
    const std::vector<std::vector<double>>& A,
    const std::vector<std::vector<double>>& B,
    std::vector<std::vector<double>>& C,
    int startRow,
    int endRow) {
    
    int n = A.size();
    for (int i = startRow; i < endRow; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < n; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

// Parallel matrix multiplication using OpenMP
std::vector<std::vector<double>> MatrixMultiplier::parallelOpenMPMultiply(
    const std::vector<std::vector<double>>& A,
    const std::vector<std::vector<double>>& B) {
    
    int n = A.size();
    std::vector<std::vector<double>> C(n, std::vector<double>(n, 0.0));
    
#ifdef _OPENMP
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < n; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
#else
    // Fallback to sequential if OpenMP not available
    return sequentialMultiply(A, B);
#endif
    
    return C;
}

// Benchmark function
std::pair<std::vector<std::vector<double>>, double> MatrixMultiplier::benchmark(
    const std::vector<std::vector<double>>& A,
    const std::vector<std::vector<double>>& B,
    const std::string& method,
    int numThreads) {
    
    auto start = std::chrono::high_resolution_clock::now();
    std::vector<std::vector<double>> result;
    
    if (method == "sequential") {
        result = sequentialMultiply(A, B);
    } else if (method == "thread") {
        result = parallelThreadMultiply(A, B, numThreads);
    } else if (method == "openmp") {
        #ifdef _OPENMP
        result = parallelOpenMPMultiply(A, B);
        #else
        std::cerr << "OpenMP not available. Using sequential fallback.\n";
        result = sequentialMultiply(A, B);
        #endif
    } else {
        std::cerr << "Unknown method: " << method << std::endl;
        return std::make_pair(result, -1.0);
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    
    return std::make_pair(result, duration);
}

// Verify correctness
bool MatrixMultiplier::verify(
    const std::vector<std::vector<double>>& C1,
    const std::vector<std::vector<double>>& C2,
    double tolerance) {
    
    int n = C1.size();
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (std::abs(C1[i][j] - C2[i][j]) > tolerance) {
                return false;
            }
        }
    }
    
    return true;
}

// Generate random matrix
std::vector<std::vector<double>> MatrixMultiplier::generateRandomMatrix(int n, double min, double max) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(min, max);
    
    std::vector<std::vector<double>> matrix(n, std::vector<double>(n));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matrix[i][j] = dis(gen);
        }
    }
    
    return matrix;
}

// Print matrix (for small matrices only)
void MatrixMultiplier::printMatrix(const std::vector<std::vector<double>>& matrix, int maxSize) {
    int n = matrix.size();
    int size = std::min(n, maxSize);
    
    std::cout << std::fixed << std::setprecision(3);
    for (int i = 0; i < size; i++) {
        std::cout << "[ ";
        for (int j = 0; j < size; j++) {
            std::cout << std::setw(8) << matrix[i][j] << " ";
        }
        if (size < n) {
            std::cout << "...";
        }
        std::cout << " ]" << std::endl;
    }
    if (size < n) {
        std::cout << "... (" << n - size << " more rows)" << std::endl;
    }
}
