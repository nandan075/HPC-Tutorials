#include <stdio.h>
#include <omp.h>

int main(void)
{
    int v[5] = {0};
    int indices[5] = {0, 1, 1, 3, 1};
    int n = 5;

    #pragma omp parallel for default(none) \
        shared(v, indices, n)
    for (int i = 0; i < n; i++) {
        #pragma omp critical
        {
            v[indices[i]] += 1;
        }
    }

    for (int i = 0; i < 5; i++) {
        printf("v[%d] = %d\n", i, v[i]);
    }

    return 0;
}