
#include <mpi.h>
#include <stdio.h>

int main(int argc, char **argv) {
    int rank, size;
    int next, previous;
    int send_value, recv_value;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    /* Find the next and previous process in the ring */
    next = (rank + 1) % size;
    previous = (rank - 1 + size) % size;

    /* Each process sends its own rank */
    send_value = rank;

    /* Send to next and receive from previous */
    MPI_Sendrecv(
        &send_value, 1, MPI_INT, next, 0,
        &recv_value, 1, MPI_INT, previous, 0,
        MPI_COMM_WORLD, MPI_STATUS_IGNORE
    );

    /* Display the received message */
    printf("Process %d received value %d from process %d\n",
           rank, recv_value, previous);

    MPI_Finalize();

    return 0;
}
