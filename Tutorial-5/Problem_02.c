
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

/* Independent computation for a comparable workload */
void dummy_computation(void) {
    volatile double work = 0.0;

    for (long i = 0; i < 2000000; i++)
        work += i * 0.000001;
}

int main(int argc, char **argv) {
    int rank;

    /* 1 MB, 10 MB and 50 MB using 4-byte integers */
    int sizes[] = {250000, 2500000, 12500000};
    int trials = 3;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    for (int s = 0; s < 3; s++) {
        int n = sizes[s];
        int *arr = malloc((size_t)n * sizeof(int));

        if (arr == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        if (rank == 0) {
            /* Process 0 initializes the array */
            for (int i = 0; i < n; i++)
                arr[i] = i;

            double total = 0.0;

            for (int t = 0; t < trials; t++) {
                int ack;

                MPI_Barrier(MPI_COMM_WORLD);

                double start = MPI_Wtime();

                /* Blocking send to Process 1 */
                MPI_Send(arr, n, MPI_INT, 1, 0,
                         MPI_COMM_WORLD);

                /* Independent work after the send */
                dummy_computation();

                /* Wait until Process 1 acknowledges receipt */
                MPI_Recv(&ack, 1, MPI_INT, 1, 1,
                         MPI_COMM_WORLD, MPI_STATUS_IGNORE);

                double elapsed = MPI_Wtime() - start;
                total += elapsed;

                printf("%d MB, Trial %d: %.6f seconds\n",
                       n * (int)sizeof(int) / 1000000,
                       t + 1, elapsed);
            }

            printf("Average for %d MB: %.6f seconds\n\n",
                   n * (int)sizeof(int) / 1000000,
                   total / trials);
        }
        else if (rank == 1) {
            for (int t = 0; t < trials; t++) {
                int ack = 1;

                MPI_Barrier(MPI_COMM_WORLD);

                /* Blocking receive from Process 0 */
                MPI_Recv(arr, n, MPI_INT, 0, 0,
                         MPI_COMM_WORLD, MPI_STATUS_IGNORE);

                /* Independent work after the receive */
                dummy_computation();

                /* Confirm that the receive and work are complete */
                MPI_Send(&ack, 1, MPI_INT, 0, 1,
                         MPI_COMM_WORLD);

                /* Verify the received array */
                printf("Received %d MB: first = %d, last = %d\n",
                       n * (int)sizeof(int) / 1000000,
                       arr[0], arr[n - 1]);
            }
        }

        free(arr);
    }

    MPI_Finalize();
    return 0;
}
