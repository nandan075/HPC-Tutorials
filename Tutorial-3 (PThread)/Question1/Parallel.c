#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <math.h>

typedef struct {
    long long points;
    long long inside;
    unsigned int seed;
} ThreadData;

void *monte_carlo(void *arg) {

    ThreadData *data = (ThreadData *)arg;

    data->inside = 0;

    for (long long i = 0; i < data->points; i++) {

        double x =
            ((double)rand_r(&data->seed) / RAND_MAX) * 2.0 - 1.0;

        double y =
            ((double)rand_r(&data->seed) / RAND_MAX) * 2.0 - 1.0;

        if (x * x + y * y <= 1.0) {
            data->inside++;
        }
    }

    return NULL;
}

int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf("Usage: %s <number_of_points> <number_of_threads>\n", argv[0]);
        return 1;
    }

    long long N = atoll(argv[1]);
    int num_threads = atoi(argv[2]);

    if (N <= 0 || num_threads <= 0) {
        printf("Invalid input.\n");
        return 1;
    }

    pthread_t threads[num_threads];
    ThreadData data[num_threads];

    long long base = N / num_threads;
    long long remainder = N % num_threads;

    struct timespec start, end;

    clock_gettime(CLOCK_MONOTONIC, &start);

    for (int i = 0; i < num_threads; i++) {

        data[i].points = base;

        if (i < remainder) {
            data[i].points++;
        }

        data[i].inside = 0;

        data[i].seed =
            (unsigned int)time(NULL) ^ (i * 1234567);

        pthread_create(
            &threads[i],
            NULL,
            monte_carlo,
            &data[i]
        );
    }

    long long total_inside = 0;

    for (int i = 0; i < num_threads; i++) {

        pthread_join(threads[i], NULL);

        total_inside += data[i].inside;
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    double pi =
        4.0 * (double)total_inside / N;

    double error =
        fabs(M_PI - pi);

    double execution_time =
        (end.tv_sec - start.tv_sec) +
        (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("\n");
    printf("Number of points : %lld\n", N);
    printf("Threads          : %d\n", num_threads);
    printf("Points inside    : %lld\n", total_inside);
    printf("Estimated Pi     : %.10f\n", pi);
    printf("Error            : %.10f\n", error);
    printf("Execution time   : %.6f seconds\n",
           execution_time);

    return 0;
}