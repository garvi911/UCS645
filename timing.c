#include <mpi.h>
#include <stdio.h>
int main(int argc, char** argv) {
MPI_Init(&argc, &argv);
int rank;
MPI_Comm_rank(MPI_COMM_WORLD, &rank);
// Start timing
double start_time = MPI_Wtime();
// Your computation here
long long sum = 0;
for (long long i = 0; i < 1000000000; i++) {
sum += i;
}
// End timing
double end_time = MPI_Wtime();
printf("Process %d: Execution time = %f seconds\n",
rank, end_time - start_time);
MPI_Finalize();
return 0;
}