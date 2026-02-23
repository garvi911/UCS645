Experiment 1: Matrix–Vector Multiplication Using Makefile
The program was divided into multiple files: main1.cpp contains the main function.
functions.cpp contains the implementation of matrix–vector multiplication.
functions.h contains function declarations.
Makefile automates compilation and linking.
The Makefile compiles each source file into object files and then links them to create the final executable named matrix_mult. The OpenMP flag was included in compilation to allow parallel execution if required.


The Makefile simplifies compilation by: Compiling only modified files, managing dependencies automatically, reducing manual compilation effort, the separation of logic into different source files improves modularity and maintainability.

Experiment 2: Correlation Between Input Vectors
The objective of this experiment was to compute the correlation between all pairs of input vectors and improve performance using OpenMP-based parallelization: Given a matrix with ny rows and nx columns, each row represents a vector. The task was to compute the correlation between every pair of vectors such that 0 ≤ j ≤ i < ny and store the results in a result matrix.

In the sequential implementation:
The mean of each row was computed, the norm of each row was calculated., pairwise correlations were computed using nested loops.

In the parallel version:
The outer loop was parallelized using OpenMP. Since each pairwise computation is independent, parallelization was safe and did not introduce race conditions.
The program accepts matrix dimensions from the command line and dynamically allocates memory for input and result matrices.
Performance Analysis: Execution time was measured using omp_get_wtime().

It was observed that:
The parallel version performed significantly faster than the sequential version, Speedup increased with the number of threads.
The improvement was not perfectly linear due to memory bandwidth limitations and thread management overhead.

Conclusion: Both experiments reinforced concepts of modular programming, compilation management, and parallel execution in distributed systems.