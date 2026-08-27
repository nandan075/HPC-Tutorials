#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <math.h>

// 3x3 Sobel Horizontal (Gx) and Vertical (Gy) kernels
int Gx[3][3] = {
    {-1,  0,  1},
    {-2,  0,  2},
    {-1,  0,  1}
};

int Gy[3][3] = {
    {-1, -2, -1},
    { 0,  0,  0},
    { 1,  2,  1}
};

// Thread argument structure
typedef struct {
    int thread_id;
    int num_threads;
    int N;
    int start_row;
    int end_row;
    const unsigned char *input;
    unsigned char *output;
} ThreadData;

// Thread worker function for row-wise edge detection
void *edge_detection_worker(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int N = data->N;
    const unsigned char *input = data->input;
    unsigned char *output = data->output;

    for (int r = data->start_row; r < data->end_row; r++) {
        for (int c = 1; c < N - 1; c++) {
            int sum_x = 0;
            int sum_y = 0;

            for (int kr = -1; kr <= 1; kr++) {
                for (int kc = -1; kc <= 1; kc++) {
                    int pixel = input[(r + kr) * N + (c + kc)];
                    sum_x += pixel * Gx[kr + 1][kc + 1];
                    sum_y += pixel * Gy[kr + 1][kc + 1];
                }
            }

            int magnitude = (int)sqrt((double)(sum_x * sum_x + sum_y * sum_y));
            if (magnitude > 255) magnitude = 255;
            output[r * N + c] = (unsigned char)magnitude;
        }
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    int N = 2048;          // Default image dimension N x N
    int num_threads = 4;   // Default thread count

    if (argc >= 2) {
        N = atoi(argv[1]);
    }
    if (argc >= 3) {
        num_threads = atoi(argv[2]);
    }

    if (N < 3 || num_threads < 1) {
        printf("Usage: %s <image_size_N> <num_threads>\n", argv[0]);
        return 1;
    }

    // Allocate memory for input and output image matrices
    unsigned char *input = (unsigned char *)malloc((size_t)N * N * sizeof(unsigned char));
    unsigned char *output = (unsigned char *)calloc((size_t)N * N, sizeof(unsigned char));

    if (!input || !output) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // Initialize synthetic image
    srand(42);
    for (size_t i = 0; i < (size_t)N * N; i++) {
        input[i] = (unsigned char)(rand() % 256);
    }

    pthread_t threads[num_threads];
    ThreadData thread_data[num_threads];

    // Only process internal rows (1 to N-2)
    int total_rows_to_process = N - 2;
    int base_rows = total_rows_to_process / num_threads;
    int extra_rows = total_rows_to_process % num_threads;

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    int current_row = 1;
    for (int i = 0; i < num_threads; i++) {
        int rows_for_this_thread = base_rows + (i < extra_rows ? 1 : 0);

        thread_data[i].thread_id = i;
        thread_data[i].num_threads = num_threads;
        thread_data[i].N = N;
        thread_data[i].start_row = current_row;
        thread_data[i].end_row = current_row + rows_for_this_thread;
        thread_data[i].input = input;
        thread_data[i].output = output;

        current_row += rows_for_this_thread;

        pthread_create(&threads[i], NULL, edge_detection_worker, &thread_data[i]);
    }

    // Wait for all worker threads to finish
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    double execution_time = (end.tv_sec - start.tv_sec) + 
                            (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("\n");
    printf("Image Dimension  : %d x %d\n", N, N);
    printf("Threads          : %d\n", num_threads);
    printf("Execution time   : %.6f seconds\n", execution_time);

    free(input);
    free(output);
    return 0;
}
