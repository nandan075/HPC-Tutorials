
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

/* Same independent computation as Problem 2 */
void dummy_computation(void) {
    volatile double work = 0.0;

    for (long i = 0; i < 2000000; i++)
        work += i * 0.000001;
}

int main(int argc, char **argv) {
    int rank;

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
                MPI_Request request;

                MPI_Barrier(MPI_COMM_WORLD);

                double start = MPI_Wtime();

                /* Start sending without waiting for completion */
                MPI_Isend(arr, n, MPI_INT, 1, 0,
                          MPI_COMM_WORLD, &request);

                /* Do independent work while send is outstanding */
                dummy_computation();

                /* Ensure sending has completed before reusing arr */
                MPI_Wait(&request, MPI_STATUS_IGNORE);

                /* Wait for receiver's acknowledgement */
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
                MPI_Request request;

                MPI_Barrier(MPI_COMM_WORLD);

                /* Start receiving without waiting for completion */
                MPI_Irecv(arr, n, MPI_INT, 0, 0,
                          MPI_COMM_WORLD, &request);

                /* Do independent work while receive is outstanding */
                dummy_computation();

                /* Received data is safe to access after this wait */
                MPI_Wait(&request, MPI_STATUS_IGNORE);

                /* Confirm receipt to Process 0 */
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
