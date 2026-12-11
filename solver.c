/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

#define N_E 9

static int test_fit(int b, int N) {
    unsigned int stride = 1u << b;
    cache_flush();
    for (int i = 0; i < N; i++)
        cache_load(i * stride);
    for (int i = 0; i < N; i++)
        if (!cache_load(i * stride))
            return 0;
    return 1;
}

static int test_fit_stride(int b, int s_test, int N) {
    unsigned int stride = 1u << (b + s_test);
    cache_flush();
    for (int i = 0; i < N; i++)
        cache_load(i * stride);
    for (int i = 0; i < N; i++)
        if (!cache_load(i * stride))
            return 0;
    return 1;
}

void solve(void) {
    int b = 0;
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);

    int low = 1, high = 8193;
    while (low + 1 < high) {
        int mid = (low + high) / 2;
        if (test_fit(b, mid))
            low = mid;
        else
            high = mid;
    }

    int s = 0, E = 0;
    int cap_min = 100000, cap_min_s = 0;
    for (int s_test = 1; s_test <= 9; s_test++) {
        int lo = 1, hi = 4097;
        while (lo + 1 < hi) {
            int mid = (lo + hi) / 2;
            if (test_fit_stride(b, s_test, mid))
                lo = mid;
            else
                hi = mid;
        }
        if (lo < cap_min) {
            cap_min = lo;
            cap_min_s = s_test;
        }
    }
    s = cap_min_s;
    E = cap_min;
    if (s < 1) s = 1;
    if (E < 1) E = 1;

    if (s == 0 || E == 0) {
        s = 5; E = 1;
    }

    int policy = POLICY_LRU;
    if (E > 1) {
        unsigned int stride = 1u << (b + s);
        int b0_survived = 0;
        for (int trial = 0; trial < 150; trial++) {
            cache_flush();
            for (int i = 0; i <= E; i++)
                cache_load(i * stride);
            if (cache_load(0)) {
                b0_survived = 1;
                break;
            }
        }
        if (b0_survived) {
            policy = POLICY_RANDOM;
        } else {
            cache_flush();
            for (int i = 0; i < E; i++)
                cache_load(i * stride);
            cache_load(0);
            cache_load(E * stride);
            if (cache_load(0))
                policy = POLICY_LRU;
            else
                policy = POLICY_FIFO;
        }
    }

    report(b, s, E, policy, write_allocate);
}
