#include <stdio.h>
#include <stdlib.h>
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

// Function to perform serial edge detection
void edge_detection_serial(unsigned char *input, unsigned char *output, int N) {
    for (int r = 1; r < N - 1; r++) {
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
}

int main(int argc, char *argv[]) {
    int N = 2048; // Default image dimension N x N
    if (argc >= 2) {
        N = atoi(argv[1]);
    }

    if (N < 3) {
        printf("Image dimension must be at least 3x3.\n");
        return 1;
    }

    printf("Serial Edge Detection on Image Size: %d x %d\n", N, N);

    // Allocate memory for input and output image matrices
    unsigned char *input = (unsigned char *)malloc((size_t)N * N * sizeof(unsigned char));
    unsigned char *output = (unsigned char *)calloc((size_t)N * N, sizeof(unsigned char));

    if (!input || !output) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // Initialize synthetic image with test pattern / random grayscale values
    srand(42);
    for (size_t i = 0; i < (size_t)N * N; i++) {
        input[i] = (unsigned char)(rand() % 256);
    }

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    // Perform Edge Detection
    edge_detection_serial(input, output, N);

    clock_gettime(CLOCK_MONOTONIC, &end);

    double time_taken = (end.tv_sec - start.tv_sec) + 
                        (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("Execution time   : %.6f seconds\n", time_taken);

    free(input);
    free(output);
    return 0;
}
