#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int token;
    int next_rank = (rank + 1) % size; // 
    int prev_rank = (rank - 1 + size) % size;

    if (rank == 0) {
        // [cite: 327] Start with an initial value of 100 in Process 0
        token = 100;
        printf("Process %d started with value: %d\n", rank, token);
        
        // Add rank and send to next [cite: 328]
        token += rank;
        MPI_Send(&token, 1, MPI_INT, next_rank, 0, MPI_COMM_WORLD);

        // [cite: 330] Final value should return to Process 0
        MPI_Recv(&token, 1, MPI_INT, prev_rank, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Process %d received final back-wrap value: %d\n", rank, token);
    } else {
        // Receive from previous process 
        MPI_Recv(&token, 1, MPI_INT, prev_rank, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        
        // [cite: 329] Print the value at each process
        printf("Process %d received value: %d\n", rank, token);

        // [cite: 328] Each process adds its rank to the value before sending
        token += rank;
        MPI_Send(&token, 1, MPI_INT, next_rank, 0, MPI_COMM_WORLD);
    }

    MPI_Finalize(); // [cite: 38, 74]
    return 0;
}