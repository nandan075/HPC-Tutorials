
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <math.h>

unsigned int nextRandom(unsigned int *seed)
{
    *seed = (*seed * 1103515245u + 12345u);
    return (*seed / 65536u) % 32768u;
}

int main(void)
{
    long long samples[] = {
        10, 100, 10000, 1000000,
        10000000, 100000000, 1000000000
    };

    int count = sizeof(samples) / sizeof(samples[0]);

    FILE *fp = fopen("pi_results.csv", "w");

    if (fp == NULL) {
        printf("Error creating CSV file.\n");
        return 1;
    }

    fprintf(fp, "Points,EstimatedPi,AbsoluteError,TimeSeconds\n");

    for (int k = 0; k < count; k++) {
        long long n = samples[k];
        long long inside = 0;

        double start = omp_get_wtime();

        #pragma omp parallel reduction(+:inside)
        {
            unsigned int seed =
                12345u + (unsigned int)omp_get_thread_num() * 98765u;

            #pragma omp for schedule(static)
            for (long long i = 0; i < n; i++) {
                double x = (double)nextRandom(&seed) / 32768.0;
                double y = (double)nextRandom(&seed) / 32768.0;

                if (x * x + y * y <= 1.0) {
                    inside++;
                }
            }
        }

        double elapsed = omp_get_wtime() - start;
        double pi_estimate = 4.0 * (double)inside / (double)n;
        double error = fabs(3.141592653589793 - pi_estimate);

        printf("Points: %lld, Pi: %.10f, Error: %.10f, Time: %.4f s\n",
               n, pi_estimate, error, elapsed);

        fprintf(fp, "%lld,%.10f,%.10f,%.6f\n",
                n, pi_estimate, error, elapsed);
    }

    fclose(fp);

    printf("\nResults saved to pi_results.csv\n");

    return 0;
}

