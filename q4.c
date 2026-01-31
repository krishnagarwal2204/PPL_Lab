//Author:Krishna Agarwal
//31st Jan 2026
//input word of length N and repeat each word rank times

#include <stdio.h>
#include <string.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size, length;
    char str[100];

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0)
    {
        printf("Enter the word: ");
        scanf("%s", str);
        length = strlen(str);
    }

    MPI_Bcast(&length, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (size != length)
    {
        if (rank == 0)
            printf("Number of processes must be equal to word length\n");
        MPI_Finalize();
        return 0;
    }

    char letter;
    MPI_Scatter(str, 1, MPI_CHAR,&letter, 1, MPI_CHAR,0, MPI_COMM_WORLD);

    char local_buf[100];
    int repeat = rank + 1;

    for (int i = 0; i < repeat; i++)
        local_buf[i] = letter;
    local_buf[repeat] = '\0';

    int recv_cnt[100], disp[100];
    int total_len = 0;

    if (rank == 0)
    {
        for (int i = 0; i < size; i++)
        {
            recv_cnt[i] = i + 1;
            disp[i] = total_len;
            total_len += recv_cnt[i];
        }
    }

    char final_str[500];

    MPI_Gatherv(local_buf, repeat, MPI_CHAR,final_str, recv_cnt, disp,MPI_CHAR, 0, MPI_COMM_WORLD);

    if (rank == 0)
    {
        final_str[total_len] = '\0';
        printf("Output: %s\n", final_str);
    }

    MPI_Finalize();
    return 0;
} 
