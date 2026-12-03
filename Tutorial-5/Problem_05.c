
#include <mpi.h>
#include <stdio.h>

int main(int argc, char **argv) {
    int rank, size;
    int row, column;
    int up = -1, down = -1, left = -1, right = -1;

    int neighbors[4];
    int received[4];
    int count = 0;
    MPI_Request requests[8];

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    /* This program requires exactly four processes */
    if (size != 4) {
        if (rank == 0)
            printf("Please run with exactly 4 processes.\n");

        MPI_Finalize();
        return 0;
    }

    /* Calculate row and column in a 2 x 2 grid */
    row = rank / 2;
    column = rank % 2;

    /* Find valid neighbors; -1 means no neighbor */
    if (row > 0) up = rank - 2;
    if (row < 1) down = rank + 2;
    if (column > 0) left = rank - 1;
    if (column < 1) right = rank + 1;

    /* Store all valid neighbors */
    if (up != -1) neighbors[count++] = up;
    if (down != -1) neighbors[count++] = down;
    if (left != -1) neighbors[count++] = left;
    if (right != -1) neighbors[count++] = right;

    int request_count = 0;

    /* Post receives from all valid neighbors first */
    for (int i = 0; i < count; i++) {
        MPI_Irecv(&received[i], 1, MPI_INT,
                  neighbors[i], 0, MPI_COMM_WORLD,
                  &requests[request_count++]);
    }

    /* Send this process's rank to every valid neighbor */
    for (int i = 0; i < count; i++) {
        MPI_Isend(&rank, 1, MPI_INT,
                  neighbors[i], 0, MPI_COMM_WORLD,
                  &requests[request_count++]);
    }

    /* Wait for all sends and receives to complete */
    MPI_Waitall(request_count, requests, MPI_STATUSES_IGNORE);

    /* Print grid coordinates and neighbor information */
    printf("Process %d: row=%d, column=%d\n",
           rank, row, column);

    printf("  Neighbors: up=%d, down=%d, left=%d, right=%d\n",
           up, down, left, right);

    for (int i = 0; i < count; i++) {
        printf("  Received value %d from neighbor %d\n",
               received[i], neighbors[i]);
    }

    MPI_Finalize();
    return 0;
}
