#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Seed random number generator uniquely for each process
    srand(time(NULL) + rank);

    // Requirement: Each process generates 10 random numbers (0-1000)
    int local_nums[10];
    int local_max = -1;
    int local_min = 1001;

    printf("Process %d generated: ", rank);
    for (int i = 0; i < 10; i++) {
        local_nums[i] = rand() % 1001;
        printf("%d ", local_nums[i]);
        
        // Requirement: Each process finds its local maximum and minimum
        if (local_nums[i] > local_max) local_max = local_nums[i];
        if (local_nums[i] < local_min) local_min = local_nums[i];
    }
    printf("\n");

    // Hint: For MPI_MAXLOC, use a struct with value and rank fields
    struct {
        int val;
        int rank;
    } local_obj_max, global_obj_max, local_obj_min, global_obj_min;

    local_obj_max.val = local_max;
    local_obj_max.rank = rank;
    local_obj_min.val = local_min;
    local_obj_min.rank = rank;

    // Requirement: Use MPI_Reduce with MPI_MAXLOC and MPI_MINLOC
    // Use MPI_2INT because the struct contains two integers
    MPI_Reduce(&local_obj_max, &global_obj_max, 1, MPI_2INT, MPI_MAXLOC, 0, MPI_COMM_WORLD);
    MPI_Reduce(&local_obj_min, &global_obj_min, 1, MPI_2INT, MPI_MINLOC, 0, MPI_COMM_WORLD);

    // Requirement: Process 0 prints the global maximum and minimum and their processes
    if (rank == 0) {
        printf("\n--- Global Results ---\n");
        printf("Global Maximum: %d (found in Process %d)\n", global_obj_max.val, global_obj_max.rank);
        printf("Global Minimum: %d (found in Process %d)\n", global_obj_min.val, global_obj_min.rank);
    }

    MPI_Finalize();
    return 0;
}