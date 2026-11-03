#define _POSIX_C_SOURCE 199309L   // za clock_gettime uz -std=c11
// restrict_demo.c
// Isti racun u dvije funkcije: bez i sa "restrict".
// Bez restrict compiler mora pretpostaviti da se pokazivaci MOGU preklapati
// (aliasing), pa uz -O3 ubacuje provjeru preklapanja u izvodenju (loop
// versioning). S restrict to obecanje otpada -> slobodna vektorizacija.

#include <stdio.h>
#include <time.h>

#define N 20000000
static float A[N], B[N], C[N];

// BEZ restrict
__attribute__((noinline))
void compute(float *a, float *b, float *c, long n) {
    for (long i = 0; i < n; i++)
        a[i] = b[i] + c[i];
}

// S restrict: a, b, c se NE preklapaju
__attribute__((noinline))
void compute_r(float * restrict a, float * restrict b,
               float * restrict c, long n) {
    for (long i = 0; i < n; i++)
        a[i] = b[i] + c[i];
}

static double ms_since(struct timespec t0) {
    struct timespec t1; clock_gettime(CLOCK_MONOTONIC, &t1);
    return (t1.tv_sec - t0.tv_sec) * 1e3 + (t1.tv_nsec - t0.tv_nsec) / 1e6;
}

int main(void) {
    for (long i = 0; i < N; i++) { B[i] = 1.0f; C[i] = 2.0f; }
    struct timespec t0;

    clock_gettime(CLOCK_MONOTONIC, &t0);
    for (int r = 0; r < 20; r++) compute(A, B, C, N);
    printf("BEZ restrict: %7.1f ms\n", ms_since(t0));

    clock_gettime(CLOCK_MONOTONIC, &t0);
    for (int r = 0; r < 20; r++) compute_r(A, B, C, N);
    printf("S   restrict: %7.1f ms\n", ms_since(t0));
    return 0;
}
