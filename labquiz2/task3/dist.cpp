#include <immintrin.h>
#include "kernels.h"

// P   : D x M, row-major. Coordinate d of point j is P[d * M + j].
// out : M x M, row-major, all 0 when your function is called.
// Compute out[i * M + j] = sum over d of (P[d * M + i] - P[d * M + j])^2.
// M is a multiple of 8.

// Part 1. Same result as dist_base (base.cpp), with the three loops in the
// order that runs fastest. Start from a copy of dist_base. For each order, ask
// which array the innermost loop walks through and with what stride.
// Measure with: make task3 args="base order"
void dist_order(const float* P, int M, int D, float* out) {
    // TODO
// for i in 0 .. M-1:
// for j in 0 .. M-1:
// s = 0
// for d in 0 .. D-1:
// t = P[d*M + i] - P[d*M + j]
// s = s + t*t
// out[i*M + j] = s

    for (int d= 0; d < D; d++)
        for (int i = 0; i < M; i++) {
            for (int j = 0; j < M; j++) {
                float t = P[d * M + i] - P[d * M + j];
                out[(size_t)i * M + j] += t*t;
            }
            
        }

}

// Part 2. Your loop order from Part 1, with AVX intrinsics (8 floats per
// __m256) on the innermost loop. See the intrinsics table in the PDF.
// Measure with: make task3 args="order simd"
void dist_simd(const float* P, int M, int D, float* out) {
    // TODO
    for (int d= 0; d < D; d++)
        for (int i = 0; i < M; i++) {
            int j = 0;
            __m256 a = _mm256_set1_ps(P[d*M+i]); 
            for (; j < M; j+=8) {
                // __m128d acc = _mm_setzero_pd();
                // set all to P [d*M +i]
                // then subtract P[d*M+j] from all
                __m256 b = _mm256_loadu_ps(&P[d*M+j]);
                b = _mm256_sub_ps(a, b);
                b = _mm256_mul_ps(b,b);
                //then write in the output order
                __m256 c = _mm256_loadu_ps(&out[(size_t)i * M + j]);
                c = _mm256_add_ps(c,b);
                _mm256_storeu_ps(&out[(size_t)i * M + j],c);

                // float t = P[d * M + i] - P[d * M + j];
                // out[(size_t)i * M + j] += t*t;
            }
            
        }
}
