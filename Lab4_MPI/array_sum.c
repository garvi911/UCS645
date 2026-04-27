#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

#define ARRAY_SIZE 100

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Each process handles a portion of the array
    int elements_per_proc = ARRAY_SIZE / size;
    int* full_array = NULL;
    int* sub_array = (int*)malloc(sizeof(int) * elements_per_proc);

    if (rank == 0) {
        full_array = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        // Requirement: Array of size 100 with values 1 to 100
        for (int i = 0; i < ARRAY_SIZE; i++) {
            full_array[i] = i + 1;
        }
    }

    // Requirement: Distribute array portions using MPI_Scatter
    MPI_Scatter(full_array, elements_per_proc, MPI_INT, 
                sub_array, elements_per_proc, MPI_INT, 
                0, MPI_COMM_WORLD);

    // Requirement: Each process computes sum of its portion
    long local_sum = 0;
    for (int i = 0; i < elements_per_proc; i++) {
        local_sum += sub_array[i];
    }
    printf("Process %d: local sum = %ld\n", rank, local_sum);

    // Requirement: Use MPI_Reduce to compute global sum
    long global_sum = 0;
    MPI_Reduce(&local_sum, &global_sum, 1, MPI_LONG, 
               MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        // Requirement: Verify result (Expected 5050)
        printf("\nGlobal sum: %ld\n", global_sum);
        printf("Verification: %s\n", (global_sum == 5050) ? "SUCCESS" : "FAILED");
        
        // Bonus: Compute and print the average value
        float average = (float)global_sum / ARRAY_SIZE;
        printf("Average value: %.2f\n", average);
        
        free(full_array);
    }

    free(sub_array);
    MPI_Finalize();
    return 0;
}