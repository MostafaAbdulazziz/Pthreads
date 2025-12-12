# Pthreads Lab - Parallel Algorithms

This project implements two classic algorithms using POSIX threads (pthreads) to demonstrate multi-threaded programming concepts.

## Overview

The assignment consists of two parts:
1. **Multi-threaded Merge Sort** - Recursive sorting using thread parallelization
2. **Matrix Multiplication** - Two different threading approaches with performance comparison

## Part 1: Merge Sort

### Description
Implements merge sort using pthreads where each recursive division creates two new threads to sort sub-arrays in parallel.

### Implementation
- Divides array into halves recursively
- Creates two threads at each level to sort left and right sub-arrays
- Merges sorted sub-arrays after thread completion
- Time complexity: O(n log n)

### Input Format
```
[number of elements]
[space-separated array elements]
```

### Compilation & Execution
```bash
gcc -pthread -Wall -o mergesort mergesort.c
./mergesort
```

### Example
**Input file (`input`):**
```
10
100 20 15 3 4 8 7 -1 0 33
```

**Output:**
```
Sorted array:
-1 0 3 4 7 8 15 20 33 100
```

## Part 2: Matrix Multiplication

### Description
Implements matrix multiplication using two different multi-threading strategies and compares their performance.

### Methods
1. **Per-Element Threading**: Creates one thread for each element in the result matrix
2. **Per-Row Threading**: Creates one thread for each row in the result matrix

### Input Format
```
[rows1] [cols1]
[matrix1 elements]
[rows2] [cols2]
[matrix2 elements]
```

### Compilation & Execution
```bash
gcc -pthread -Wall -o matrix matrix.c
./matrix
```

### Example
**Input file (`input`):**
```
3 5
1 -2 3 4 5
1 2 -3 4 5
-1 2 3 4 5
5 4
-1 2 3 4
1 -2 3 4
1 2 -3 4
1 2 3 -4
-1 -2 -3 -4
```

**Output:**
```
-1 10 -15 -28
-3 -10 15 -36
5 -2 -9 -20
END1 0.000476
-1 10 -15 -28
-3 -10 15 -36
5 -2 -9 -20
END2 0.000051
```

## Performance Analysis

### Matrix Multiplication Results
- **Method 1 (Per-Element)**: ~0.000476 seconds
- **Method 2 (Per-Row)**: ~0.000051 seconds

**Method 2 is approximately 9x faster**

### Justification
- **Thread Overhead**: Method 1 creates significantly more threads (rows × cols) compared to Method 2 (rows only)
- **Context Switching**: Excessive thread creation leads to higher context switching overhead
- **Work Distribution**: Method 2 balances parallelism with efficiency by giving each thread substantial work
- **Optimal Threading**: For small to medium matrices, fewer threads with more work per thread outperforms many threads with minimal work

## Requirements

- GCC compiler with pthread support
- POSIX-compliant system (Linux/Unix/macOS)
- Input file named `input` in the working directory

## File Structure
```
.
├── mergesort.c          # Part 1: Merge sort implementation
├── matrix.c             # Part 2: Matrix multiplication implementation
├── input                # Input file for testing
├── Makefile            # Build configuration
└── README.md           # This file
```

## Makefile Usage

```bash
make                    # Compile all programs
make mergesort         # Compile merge sort only
make matrix            # Compile matrix multiplication only
make clean             # Remove compiled binaries
```

## Notes

- Both programs read from a file named `input` in the current directory
- Ensure proper input format to avoid runtime errors
- Thread creation has overhead; performance benefits depend on problem size and system resources
- For very large datasets, consider thread pooling to manage resources efficiently
