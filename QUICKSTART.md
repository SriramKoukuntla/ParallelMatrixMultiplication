# Quick Start Guide

## Build and Run (5 minutes)

### Option 1: Using CMake

```bash
cd DSA-Python/C++/ParallelMatrixMultiplication
mkdir build
cd build
cmake ..
cmake --build .
./ParallelMatrixMultiplication  # or ParallelMatrixMultiplication.exe on Windows
```

### Option 2: Using Makefile

```bash
cd DSA-Python/C++/ParallelMatrixMultiplication
make
./ParallelMatrixMultiplication
```

## What You'll See

The program will benchmark matrix multiplication at three sizes:
- **256×256**: Small matrix (overhead may dominate)
- **512×512**: Medium matrix (moderate speedup)
- **1024×1024**: Large matrix (best speedup)

For each size, you'll see:
- Sequential time
- Thread-based parallel times (1, 2, 4, 8 threads)
- OpenMP parallel time
- Speedup calculations
- Correctness verification

## Expected Performance

Typical results on a 4-8 core CPU:
- **256×256**: 1-2x speedup with 4+ threads
- **512×512**: 2-4x speedup with 4+ threads
- **1024×1024**: 3-6x speedup with 4+ threads

## Modifying the Code

### Add More Matrix Sizes

Edit `main.cpp`, line 14:
```cpp
std::vector<int> sizes = {256, 512, 1024, 2048};  // Add 2048
```

### Test More Threads

Edit `main.cpp`, line 17:
```cpp
std::vector<int> threadCounts = {1, 2, 4, 8, 16};  // Add 16 threads
```

### Disable OpenMP

Comment out OpenMP sections in `main.cpp` if you don't have it installed.

## Troubleshooting

**Build fails with OpenMP**: 
```bash
# Linux
sudo apt-get install libomp-dev

# macOS
brew install libomp

# Windows (MSVC)
# OpenMP should be included in Visual Studio
```

**"pthread" errors**: Add `-pthread` flag to compilation

**Program crashes**: Check that matrix size isn't too large for available memory

## Next Steps

1. Run the benchmarks and observe speedup patterns
2. Modify matrix sizes to see how it affects performance
3. Try implementing cache blocking (tiling) for better cache usage
4. Experiment with different scheduling strategies in OpenMP

Happy parallel programming! 🚀
