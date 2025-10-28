# Parallel Matrix Multiplication in C++

## Overview

This project demonstrates parallel matrix multiplication using C++ with two different parallelization approaches:
1. **std::thread** - Manual thread management
2. **OpenMP** - Directive-based parallelization

The program benchmarks performance across different matrix sizes (256×256, 512×512, 1024×1024) and thread counts, measuring speedup relative to sequential execution.

## Learning Objectives

- **Parallel Programming Fundamentals**: Understanding how to divide work among multiple threads
- **Thread Synchronization**: Managing concurrent access to shared data
- **Performance Measurement**: Benchmarking and analyzing parallel performance
- **Scalability Analysis**: Understanding how performance scales with number of threads
- **Amdahl's Law**: Recognizing limits of parallelization

## Features

### Implementations

1. **Sequential Multiplication**: Traditional O(n³) triple loop implementation
2. **Thread-Based Parallel**: Distributes rows across multiple threads using `std::thread`
3. **OpenMP Parallel**: Uses `#pragma omp parallel for` for automatic parallelization

### Key Features

- ✅ Correctness verification for all implementations
- ✅ Performance benchmarking with timing measurements
- ✅ Speedup calculation and reporting
- ✅ Support for configurable thread counts
- ✅ Random matrix generation for testing
- ✅ Optional matrix visualization (for small matrices)

## Building the Project

### Prerequisites

- C++ compiler with C++17 support (g++, clang++, or MSVC)
- CMake (version 3.10 or higher)
- OpenMP support (optional, but recommended)

### Build Instructions

#### Using CMake (Recommended)

```bash
# Create build directory
mkdir build
cd build

# Configure
cmake ..

# Build
cmake --build .

# Run
./ParallelMatrixMultiplication
```

#### Using Makefile (Alternative)

If you prefer a simple Makefile, create one manually:

```makefile
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O3 -fopenmp
SOURCES = main.cpp matrix_multiply.cpp
OBJECTS = $(SOURCES:.cpp=.o)
TARGET = ParallelMatrixMultiplication

all: $(TARGET)

$(TARGET): $(OBJECTS)
    $(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

%.o: %.cpp
    $(CXX) $(CXXFLAGS) -c $<

clean:
    rm -f $(OBJECTS) $(TARGET)
```

Then build with:
```bash
make
```

## Usage

Run the compiled executable:

```bash
./ParallelMatrixMultiplication
```

The program will:
1. Generate random matrices of sizes 256×256, 512×512, and 1024×1024
2. Multiply them using sequential, thread-based, and OpenMP methods
3. Measure execution time for each method
4. Calculate speedup ratios
5. Verify correctness by comparing results

### Expected Output

```
========================================
Parallel Matrix Multiplication Benchmark
========================================

========================================
Matrix Size: 256x256
========================================
Generating random matrices...

--- Sequential Version ---
Time: 123 ms

--- Thread-Based Parallel Version ---
Threads:  1 | Time:    125 ms | Speedup: 0.98x
Threads:  2 | Time:     65 ms | Speedup: 1.89x
Threads:  4 | Time:     35 ms | Speedup: 3.51x
Threads:  8 | Time:     32 ms | Speedup: 3.84x

--- OpenMP Parallel Version ---
Time: 34 ms | Speedup: 3.62x
...
```

## Performance Analysis

### What to Observe

1. **Speedup**: How much faster the parallel versions are compared to sequential
2. **Scalability**: Whether performance improves with more threads
3. **Diminishing Returns**: After how many threads performance plateaus
4. **Matrix Size Impact**: How matrix size affects performance gains

### Key Concepts

- **Amdahl's Law**: There's a limit to speedup based on sequential portions
- **Cache Effects**: How memory locality impacts performance
- **Overhead**: Thread creation and synchronization costs
- **Load Balancing**: Ensuring work is evenly distributed

## Project Structure

```
ParallelMatrixMultiplication/
├── CMakeLists.txt           # CMake configuration
├── README.md                # This file
├── main.cpp                 # Main program with benchmarking
├── matrix_multiply.h        # Header file with function declarations
└── matrix_multiply.cpp      # Implementation of all methods
```

## Implementation Details

### Sequential Multiplication

```cpp
for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
        for (int k = 0; k < n; k++) {
            C[i][j] += A[i][k] * B[k][j];
        }
    }
}
```

### Thread-Based Parallel

- Divides rows among threads
- Each thread computes a contiguous range of rows
- Uses `std::thread` for manual thread management
- Join threads before returning result

### OpenMP Parallel

- Uses compiler directives for automatic parallelization
- Thread management handled by OpenMP runtime
- More concise code with automatic load balancing

## Optional Extensions

### 1. Cache Blocking (Tiling)

Improve memory locality by multiplying submatrices:

```cpp
for (int ii = 0; ii < n; ii += blockSize) {
    for (int jj = 0; jj < n; jj += blockSize) {
        for (int kk = 0; kk < n; kk += blockSize) {
            // Multiply block
        }
    }
}
```

### 2. Dynamic Scheduling

Use OpenMP's dynamic scheduling:

```cpp
#pragma omp parallel for schedule(dynamic)
```

### 3. Profiling

Use profiling tools to identify bottlenecks:
- **gprof**: `g++ -pg ...`
- **Valgrind**: `valgrind --tool=callgrind ./program`
- **perf**: `perf record ./program`

## Results Analysis

### Typical Observations

1. **Small Matrices (256×256)**:
   - Overhead dominates
   - Minimal speedup or slowdown

2. **Medium Matrices (512×512)**:
   - Moderate speedup (2-4x)
   - Optimal thread count around 4-8

3. **Large Matrices (1024×1024)**:
   - Best speedup (3-6x)
   - More threads helpful

### Limitations

- Limited by memory bandwidth
- Cache misses reduce performance
- Amdahl's Law limits maximum speedup
- Diminishing returns after 4-8 threads (typically)

## Troubleshooting

### OpenMP Not Available

If you see "OpenMP not available" warnings:
- Install OpenMP: `sudo apt-get install libomp-dev` (Linux)
- Or use without OpenMP (thread version still works)

### Compilation Errors

- Ensure C++17 support: `-std=c++17`
- Link pthread library: `-lpthread`
- Enable OpenMP: `-fopenmp`

### Incorrect Results

- Check that all implementations produce identical results
- Verify with tolerance-based comparison
- Inspect for race conditions in parallel code

## References

- [OpenMP Documentation](https://www.openmp.org/)
- [C++ Thread Support](https://en.cppreference.com/w/cpp/thread)
- [Amdahl's Law](https://en.wikipedia.org/wiki/Amdahl%27s_law)
- [Matrix Multiplication Algorithm](https://en.wikipedia.org/wiki/Matrix_multiplication_algorithm)

## License

This is an educational project for learning parallel programming concepts.
