#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

#define VECTOR_SIZE 8

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Each process receives an equal portion of both vectors
    int elements_per_proc = VECTOR_SIZE / size;
    int* sub_a = (int*)malloc(sizeof(int) * elements_per_proc);
    int* sub_b = (int*)malloc(sizeof(int) * elements_per_proc);

    // Initializing vectors on all processes for simplicity in this exercise
    int vec_a[VECTOR_SIZE] = {1, 2, 3, 4, 5, 6, 7, 8};
    int vec_b[VECTOR_SIZE] = {8, 7, 6, 5, 4, 3, 2, 1};

    // Distribute vectors using MPI_Scatter
    MPI_Scatter(vec_a, elements_per_proc, MPI_INT, 
                sub_a, elements_per_proc, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Scatter(vec_b, elements_per_proc, MPI_INT, 
                sub_b, elements_per_proc, MPI_INT, 0, MPI_COMM_WORLD);

    // Each process computes its partial dot product
    long local_dot_product = 0;
    for (int i = 0; i < elements_per_proc; i++) {
        local_dot_product += (sub_a[i] * sub_b[i]);
    }
    printf("Process %d: Partial dot product = %ld\n", rank, local_dot_product);

    // Use MPI_Reduce to sum partial products into the global total
    long global_dot_product = 0;
    MPI_Reduce(&local_dot_product, &global_dot_product, 1, MPI_LONG, 
               MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        // Expected result: 120
        printf("\nGlobal Dot Product: %ld\n", global_dot_product);
        printf("Verification: %s\n", (global_dot_product == 120) ? "SUCCESS" : "FAILED");
    }

    free(sub_a);
    free(sub_b);
    MPI_Finalize();
    return 0;
}