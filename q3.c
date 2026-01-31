//Author:Krishna Agarwal
//31st Jan 2026
//input a 4x4 matrix and display in such a way that each row is the sum of the previous row


#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int mat[4][4], out[4][4];
    int block[4], prefix[4];

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size != 4)
    {
        if (rank == 0)
            printf("This program requires exactly 4 processes.\n");
        MPI_Finalize();
        return 0;
    }

    if (rank == 0)
    {
        printf("Enter 4x4 matrix:\n");
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
            	scanf("%d", &mat[i][j]);
    }

    MPI_Scatter(mat, 4, MPI_INT,block, 4, MPI_INT,0, MPI_COMM_WORLD);

    MPI_Scan(block, prefix, 4, MPI_INT,MPI_SUM, MPI_COMM_WORLD);

    MPI_Gather(prefix, 4, MPI_INT,out, 4, MPI_INT,0, MPI_COMM_WORLD);

    if (rank == 0)
    {
        printf("Output Matrix:\n");
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 4; j++)
                printf("%d ", out[i][j]);
            printf("\n");
        }
    }

    MPI_Finalize();
    return 0;
}
