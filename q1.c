//Author:Krishna Agarwal
//31st Jan 2026
//calculate 1!+2!+3!+.....+N! using N processes with scan.Also habdle errors.n
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    int rank, size, n;
    unsigned long fact_local, fact_scan;
    unsigned long sum_local, sum_global;
    int status;
    char err_msg[MPI_MAX_ERROR_STRING];
    int msg_len;

    status = MPI_Init(&argc, &argv);
    if (status != MPI_SUCCESS)
    {
        MPI_Error_string(status, err_msg, &msg_len);
        printf("%s\n", err_msg);
        MPI_Abort(MPI_COMM_WORLD, status);
    }

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0)
    {
        if (argc != 2)
        {
            printf("Usage: mpirun -np N ./a.out <N>\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        n = atoi(argv[1]);

        if (n <= 0 || n != size)
        {
            printf("N must be positive and equal to number of processes\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
    }

    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);

    fact_local = rank + 1;

    MPI_Scan(&fact_local, &fact_scan, 1,
             MPI_UNSIGNED_LONG, MPI_PROD, MPI_COMM_WORLD);

    sum_local = fact_scan;

    MPI_Reduce(&sum_local, &sum_global, 1,
               MPI_UNSIGNED_LONG, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0)
        printf("Result = %lu\n", sum_global);

    MPI_Finalize();
    return 0;
}
