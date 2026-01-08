#include "../include/hash.h"
#include "../include/SplitMix64.h"
#include "../include/bloom.h"

#include <math.h>
#include <stdio.h>
#include <stdint.h>

static double theory_fpr(size_t m, size_t n, size_t k) {
    double p = pow(1 - exp(-((double)k * n) / m), k);
    return p;
}

static double do_bloom(size_t m, size_t n, size_t k) {
    const uint64_t seed = 40;
    hash(m, k, seed);

    BloomFilter bf;
    bloom_init(&bf, m, k);
    if (!bf.bit_array) {
        hash_free();
        return 1.0;
    }

    RNG r;
    rng_seed(&r, seed);

    for (size_t i = 0; i < n; ++i) {
        if (bloom_insert(&bf, i)) {
            bloom_free(&bf);
            hash_free();
            return 1.0;
        }
    }

    const size_t q = 200000;
    size_t false_pos = 0;
    for (size_t i = 0; i < q; ++i) {
        uint64_t x = rng(&r) + (uint64_t)n + 1; // Avoid overlap with inserted
        if (bloom_query(&bf, x)) {
            ++false_pos;
        }
    }

    double fpr = (double)false_pos / (double)q;

    bloom_free(&bf);
    hash_free();
    return fpr;
}

int main(void) {
    FILE *fp = fopen("bloom_fpr_results_k_const.csv", "w");
    if (!fp) return 1;
    fprintf(fp, "test,n,m,k,measured_fpr,theory_fpr\n");

    for (size_t n = 10000; n <= 100000; n += 10000) {
        size_t m = n * 10;
        double ratio = (double)m / (double)n;
        size_t k = (size_t)llround(ratio * log(2.0));
        if (k < 3) k = 3;
        double fpr = do_bloom(m, n, k);
        double theor = theory_fpr(m, n, k);
        fprintf(fp, "vary_n,%zu,%zu,%zu,%.6f,%.6f\n", n, m, k, fpr, theor);
    }
    fclose(fp);

    FILE *fp2 = fopen("bloom_fpr_results_var_k.csv", "w");
    if (!fp2) return 1;
    fprintf(fp2, "test,n,m,k,measured_fpr\n");

    const size_t n_fixed = 10000;
    const size_t m_fixed = 100000;
    for (size_t k = 3; k <= 15; ++k) {
        double fpr = do_bloom(m_fixed, n_fixed, k);
        fprintf(fp2, "vary_k,%zu,%zu,%zu,%.6f\n", n_fixed, m_fixed, k, fpr);
    }
    fclose(fp2);

    FILE *f_per_k = fopen("bloom_fpr_results_constant.csv", "w");
    if (!f_per_k) return 1;
    fprintf(f_per_k, "c,test,n,m,k,measured_fpr,theory_fpr\n");

    FILE *f_summary = fopen("bloom_fpr_opt_summary.csv", "w");
    if (!f_summary) {
        fclose(f_per_k);
        return 1;
    }
    fprintf(f_summary, "c,n,m,k_theory,k_empirical,measured_empirical,theory_at_k_empirical\n");

    double c_values[] = {2,4,6,8,10,12,14,16,18,20};
    size_t nc = sizeof(c_values) / sizeof(c_values[0]);

    size_t n_values[] = {10000, 20000, 50000, 100000};
    size_t nn = sizeof(n_values) / sizeof(n_values[0]);

    const size_t k_min = 1;
    const size_t k_max = 32;

    for (size_t ii = 0; ii < nn; ++ii) {
        size_t n_val = n_values[ii];
        for (size_t jj = 0; jj < nc; ++jj) {
            double c = c_values[jj];
            size_t m = (size_t)llround((double)n_val * c);
            double best_meas = 1.0;
            size_t best_k = k_min;
            for (size_t k = k_min; k <= k_max; ++k) {
                double meas = do_bloom(m, n_val, k);
                double theor = theory_fpr(m, n_val, k);
                fprintf(f_per_k, "%.6f,vary_k,%zu,%zu,%zu,%.6f,%.6f\n", c, n_val, m, k, meas, theor);
                if (meas < best_meas) {
                    best_meas = meas;
                    best_k = k;
                }
            }
            double k_theory_real = c * log(2.0);
            size_t k_theory = (size_t)llround(k_theory_real);
            if (k_theory < 1) k_theory = 1;
            double theory_at_best = theory_fpr(m, n_val, best_k);
            fprintf(f_summary, "%.6f,%zu,%zu,%zu,%zu,%.6f,%.6f\n",
                    c, n_val, m, k_theory, best_k, best_meas, theory_at_best);
        }
    }

    fclose(f_per_k);
    fclose(f_summary);
    return 0;
}