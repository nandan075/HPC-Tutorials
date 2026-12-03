#include <stdio.h>
#include <omp.h>

int main(void)
{
    const int n = 12;
    double start, end;

    omp_set_num_threads(2);

    start = omp_get_wtime();

    #pragma omp parallel
    {
        int tid = omp_get_thread_num();

        #pragma omp for schedule(static)
        for (int i = 1; i < n; i++) {
            for (volatile long long j = 0; j < (long long)i * 100000; j++);
        }

        /* The implicit barrier above makes threads wait. */

        #pragma omp for schedule(static)
        for (int i = 1; i < n; i++) {
            for (volatile long long j = 0;
                 j < (long long)(n - i) * 100000; j++);
        }

        printf("Thread %d finished both loops.\n", tid);
    }

    end = omp_get_wtime();

    printf("Total execution time: %.6f seconds\n", end - start);

    return 0;
}