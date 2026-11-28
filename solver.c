/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

static int all_hit(int count, uint32_t stride)
{
    int i;

    cache_flush();
    for (i = 0; i < count; i++)
        cache_load((uint32_t)i * stride);
    for (i = 0; i < count; i++) {
        if (!cache_load((uint32_t)i * stride))
            return 0;
    }
    return 1;
}

void solve(void)
{
    int b = 0, s = 0, E = 1;
    int policy, write_allocate;
    int candidate, trial, hits;
    uint32_t stride;

    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    stride = 1u << (b + 9);
    for (candidate = 2; candidate <= 16; candidate++) {
        if (all_hit(candidate, stride))
            E = candidate;
        else
            break;
    }

    for (candidate = 1; candidate <= 9; candidate++) {
        stride = 1u << (b + candidate);
        if (!all_hit(E + 1, stride)) {
            s = candidate;
            break;
        }
    }

    cache_flush();
    cache_store(0);
    write_allocate = cache_load(0);

    if (E == 1) {
        policy = POLICY_LRU;
    } else {
        stride = 1u << (b + s);
        hits = 0;
        for (trial = 0; trial < 256; trial++) {
            cache_flush();
            for (candidate = 0; candidate < E; candidate++)
                cache_load((uint32_t)candidate * stride);
            cache_load(0);
            cache_load((uint32_t)E * stride);
            hits += cache_load(0);
        }
        if (hits == 256)
            policy = POLICY_LRU;
        else if (hits == 0)
            policy = POLICY_FIFO;
        else
            policy = POLICY_RANDOM;
    }

    /* DONE: Find s, E, policy and write_allocate, then report them here. */
    report(b, s, E, policy, write_allocate);
}
