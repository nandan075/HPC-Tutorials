
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define BLOCK 500

int main(int argc, char *argv[])
{
    int rank, size;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int dimensions[] = {10, 100, 1000};

    for (int test = 0; test < 3; test++)
    {
        int N = dimensions[test];
        int total = N * N;

        int *A = malloc(total * sizeof(int));
        int *B = malloc(total * sizeof(int));
        int *C = NULL;

        int blocks = (total + BLOCK - 1) / BLOCK;

        int *sendcounts = calloc(size, sizeof(int));
        int *displs = calloc(size, sizeof(int));

        int *send_idx = NULL;
        int *gather_values = NULL;

        // Process 0 generates matrices
        if (rank == 0)
        {
            srand(10);

            for (int i = 0; i < total; i++)
            {
                A[i] = rand() % 10;
                B[i] = rand() % 10;
            }

            C = calloc(total, sizeof(int));
        }

        // Broadcast matrices to all processes
        MPI_Bcast(A, total, MPI_INT, 0, MPI_COMM_WORLD);
        MPI_Bcast(B, total, MPI_INT, 0, MPI_COMM_WORLD);

        if (rank == 0)
        {
            // Calculate number of elements assigned
            // to each process using block cyclic distribution

            for (int b = 0; b < blocks; b++)
            {
                int owner = b % size;

                int start = b * BLOCK;
                int end = start + BLOCK;

                if (end > total)
                    end = total;

                sendcounts[owner] += end - start;
            }

            // Calculate displacements
            displs[0] = 0;

            for (int p = 1; p < size; p++)
            {
                displs[p] = displs[p - 1] + sendcounts[p - 1];
            }

            send_idx = malloc(total * sizeof(int));
            gather_values = malloc(total * sizeof(int));

            int *position = malloc(size * sizeof(int));

            for (int p = 0; p < size; p++)
                position[p] = displs[p];

            // Arrange indices in block cyclic order
            for (int b = 0; b < blocks; b++)
            {
                int owner = b % size;

                int start = b * BLOCK;
                int end = start + BLOCK;

                if (end > total)
                    end = total;

                for (int i = start; i < end; i++)
                {
                    send_idx[position[owner]++] = i;
                }
            }

            free(position);
        }

        // Share element counts with all processes
        MPI_Bcast(sendcounts, size, MPI_INT, 0, MPI_COMM_WORLD);

        int local_count = sendcounts[rank];

        int *local_idx = malloc(
            (local_count > 0 ? local_count : 1) * sizeof(int)
        );

        int *local_values = malloc(
            (local_count > 0 ? local_count : 1) * sizeof(int)
        );

        // Scatter variable-sized index arrays
        MPI_Scatterv(
            send_idx,
            sendcounts,
            displs,
            MPI_INT,
            local_idx,
            local_count,
            MPI_INT,
            0,
            MPI_COMM_WORLD
        );

        // Each process independently computes
        // its assigned matrix elements

        for (int t = 0; t < local_count; t++)
        {
            int index = local_idx[t];

            int row = index / N;
            int col = index % N;

            int sum = 0;

            for (int k = 0; k < N; k++)
            {
                sum += A[row * N + k] *
                       B[k * N + col];
            }

            local_values[t] = sum;
        }

        // Gather variable-sized results
        MPI_Gatherv(
            local_values,
            local_count,
            MPI_INT,
            gather_values,
            sendcounts,
            displs,
            MPI_INT,
            0,
            MPI_COMM_WORLD
        );

        // Process 0 reconstructs final matrix
        if (rank == 0)
        {
            for (int p = 0; p < size; p++)
            {
                for (int t = 0; t < sendcounts[p]; t++)
                {
                    int pos = displs[p] + t;

                    int index = send_idx[pos];

                    C[index] = gather_values[pos];
                }
            }

            printf("\nMatrix size: %d x %d\n", N, N);
            printf("Total elements: %d\n", total);
            printf("Number of processes: %d\n", size);
            printf("Block size: %d\n", BLOCK);

            printf("Matrix multiplication completed.\n");

            if (N == 10)
            {
                printf("\nResult Matrix C:\n");

                for (int i = 0; i < N; i++)
                {
                    for (int j = 0; j < N; j++)
                    {
                        printf("%5d ", C[i * N + j]);
                    }

                    printf("\n");
                }
            }

            free(C);
            free(send_idx);
            free(gather_values);
        }

        free(A);
        free(B);
        free(sendcounts);
        free(displs);
        free(local_idx);
        free(local_values);
    }

    MPI_Finalize();

    return 0;
}
