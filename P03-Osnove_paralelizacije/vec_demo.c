#include <stdio.h>
#include <time.h>
#define N 20000000
static float a[N], b[N], c[N];

int main(void) {
    for (long i = 0; i < N; i++) {
      a[i]=1.0001f;
      b[i]=2.0f;
    }

    struct timespec t0,t1;
    clock_gettime(CLOCK_MONOTONIC,&t0);

    for (int rep = 0; rep < 10; rep++)
        for (long i = 0; i < N; i++)
            c[i] = a[i]*b[i] + c[i];        // množi-zbroji (SAXPY)

    clock_gettime(CLOCK_MONOTONIC,&t1);

    double ms=(t1.tv_sec-t0.tv_sec)*1e3+(t1.tv_nsec-t0.tv_nsec)/1e6;
    
    printf("vrijeme: %.1f ms\n", ms);
    return 0;
}
