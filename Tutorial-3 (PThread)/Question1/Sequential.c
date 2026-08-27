#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main(int argc, char *argv[]) {

    if (argc != 2) {
        printf("Usage: %s <number_of_points>\n", argv[0]);
        return 1;
    }

    long long N = atoll(argv[1]);

    long long inside = 0;

    srand(time(NULL));

    clock_t start = clock();

    for (long long i = 0; i < N; i++) {

        double x = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
        double y = ((double)rand() / RAND_MAX) * 2.0 - 1.0;

        if (x * x + y * y <= 1.0) {
            inside++;
        }
    }

    clock_t end = clock();

    double pi = 4.0 * (double)inside / N;

    double error = fabs(M_PI - pi);

    double time_taken =
        (double)(end - start) / CLOCKS_PER_SEC;

    printf("Number of points : %lld\n", N);
    printf("Points inside    : %lld\n", inside);
    printf("Estimated Pi     : %.10f\n", pi);
    printf("Error            : %.10f\n", error);
    printf("Execution time   : %.6f seconds\n", time_taken);

    return 0;
}