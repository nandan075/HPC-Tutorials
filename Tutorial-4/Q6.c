#include <stdio.h>
#include <omp.h>

int main(void)
{
    int n = 16;

    omp_set_num_threads(4);

    printf("OpenMP default loop scheduling test\n\n");

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        printf("Iteration %2d executed by thread %d\n",
               i, omp_get_thread_num());
    }

    return 0;
}