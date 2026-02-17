#include <stdio.h>
#include <omp.h>

#define N 500

int main(){
    static double A[N][N], B[N][N], C[N][N];

    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++){
            A[i][j]=1;
            B[i][j]=1;
            C[i][j]=0;
        }

    double start = omp_get_wtime();

    #pragma omp parallel for collapse(2)
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            for(int k=0;k<N;k++){
                C[i][j]+=A[i][k]*B[k][j];
            }
        }
    }

    double end = omp_get_wtime();

    printf("2D Threading Time = %f\n", end-start);
}
