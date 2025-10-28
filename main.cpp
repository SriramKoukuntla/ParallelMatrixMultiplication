#include "matrix_multiply.h"
#include <iostream>
#include <iomanip>
#include <vector>

int main() {
    std::cout << "========================================\n";
    std::cout << "Parallel Matrix Multiplication Benchmark\n";
    std::cout << "========================================\n\n";
    
    // Test matrix sizes
    std::vector<int> sizes = {256, 512, 1024};
    
    // Number of threads to test for thread-based version
    std::vector<int> threadCounts = {1, 2, 4, 8};
    
    for (int n : sizes) {
        std::cout << "\n========================================\n";
        std::cout << "Matrix Size: " << n << "x" << n << "\n";
        std::cout << "========================================\n";
        
        // Generate random matrices
        std::cout << "Generating random matrices...\n";
        auto A = MatrixMultiplier::generateRandomMatrix(n);
        auto B = MatrixMultiplier::generateRandomMatrix(n);
        
        // Benchmark sequential version
        std::cout << "\n--- Sequential Version ---\n";
        auto [seqResult, seqTime] = MatrixMultiplier::benchmark(A, B, "sequential");
        std::cout << "Time: " << seqTime << " ms\n";
        
        // Benchmark thread-based versions
        std::cout << "\n--- Thread-Based Parallel Version ---\n";
        for (int numThreads : threadCounts) {
            auto [threadResult, threadTime] = MatrixMultiplier::benchmark(A, B, "thread", numThreads);
            double speedup = static_cast<double>(seqTime) / threadTime;
            
            std::cout << "Threads: " << std::setw(2) << numThreads 
                      << " | Time: " << std::setw(6) << threadTime << " ms"
                      << " | Speedup: " << std::fixed << std::setprecision(2) << speedup << "x\n";
            
            // Verify correctness
            if (!MatrixMultiplier::verify(seqResult, threadResult)) {
                std::cerr << "WARNING: Thread version with " << numThreads 
                         << " threads produced incorrect results!\n";
            }
        }
        
        // Benchmark OpenMP version
        std::cout << "\n--- OpenMP Parallel Version ---\n";
        auto [ompResult, ompTime] = MatrixMultiplier::benchmark(A, B, "openmp");
        double speedup = static_cast<double>(seqTime) / ompTime;
        
        std::cout << "Time: " << ompTime << " ms"
                  << " | Speedup: " << std::fixed << std::setprecision(2) << speedup << "x\n";
        
        // Verify correctness
        if (!MatrixMultiplier::verify(seqResult, ompResult)) {
            std::cerr << "WARNING: OpenMP version produced incorrect results!\n";
        }
        
        // Display matrix sample (only for small matrices)
        if (n <= 8) {
            std::cout << "\nMatrix A (sample):\n";
            MatrixMultiplier::printMatrix(A);
            
            std::cout << "\nMatrix B (sample):\n";
            MatrixMultiplier::printMatrix(B);
            
            std::cout << "\nResult (sample):\n";
            MatrixMultiplier::printMatrix(seqResult);
        }
    }
    
    std::cout << "\n========================================\n";
    std::cout << "Benchmark Complete!\n";
    std::cout << "========================================\n";
    
    return 0;
}
