/* Claim-01 independent derivation (v2, memory-lean):
 * derangements of [n] avoiding 1234, definition-driven, NO expected terms in this file.
 *  - dp_count(n, derange): exact DP over (used-value bitmask, patience tails t2/t3),
 *    direct table iteration (no snapshot buffer), tables grow on demand.
 *  - brute_count(n): naive enumeration of all n! permutations; leaf check =
 *    fixed-point scan + O(n^2) LIS DP (structurally independent of the pile DP).
 * Output written incrementally to terms.csv with fflush per line. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct { uint64_t *keys; uint64_t *vals; size_t cap; size_t n; } Table;
static uint64_t mix64(uint64_t x) {
    x += 0x9E3779B97F4A7C15ULL;
    x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
    x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
    return x ^ (x >> 31);
}
static void t_init(Table *t, size_t mincap) {
    size_t c = 1024; while (c < mincap) c <<= 1;
    t->keys = calloc(c, sizeof(uint64_t)); t->vals = calloc(c, sizeof(uint64_t));
    if (!t->keys || !t->vals) { fprintf(stderr, "OOM in t_init\n"); exit(2); }
    t->cap = c; t->n = 0;
}
static void t_free(Table *t) { free(t->keys); free(t->vals); t->cap = t->n = 0; }
static void t_grow(Table *t) {
    Table o = *t; size_t c = o.cap * 2;
    t->keys = calloc(c, sizeof(uint64_t)); t->vals = calloc(c, sizeof(uint64_t));
    if (!t->keys || !t->vals) { fprintf(stderr, "OOM in t_grow cap=%zu\n", c); exit(2); }
    t->cap = c; t->n = o.n;
    for (size_t i = 0; i < o.cap; i++) if (o.keys[i]) {
        uint64_t k = o.keys[i]; size_t j = mix64(k) & (c - 1);
        while (t->keys[j]) j = (j + 1) & (c - 1);
        t->keys[j] = k; t->vals[j] = o.vals[i];
    }
    free(o.keys); free(o.vals);
}
static void t_add(Table *t, uint64_t k, uint64_t delta) {
    if ((t->n + 1) * 2 > t->cap) t_grow(t);
    size_t j = mix64(k) & (t->cap - 1);
    while (t->keys[j] && t->keys[j] != k) j = (j + 1) & (t->cap - 1);
    if (!t->keys[j]) { t->keys[j] = k; t->n++; }
    t->vals[j] += delta;
}

/* state key: 1 + (mask<<10 | t2<<5 | t3); unpack subtracts the offset. */
static uint64_t dp_count(int n, int derange) {
    Table cur, nxt;
    t_init(&cur, 1024);
    t_add(&cur, 1ULL, 1ULL); /* empty prefix */
    for (int i = 1; i <= n; i++) {
        t_init(&nxt, (size_t)(cur.n * 3 + 64));
        for (size_t j = 0; j < cur.cap; j++) {
            uint64_t k = cur.keys[j];
            if (!k) continue;
            uint64_t cnt = cur.vals[j];
            uint64_t packed = k - 1;
            uint32_t mask = (uint32_t)(packed >> 10);
            int t2 = (int)((packed >> 5) & 31), t3 = (int)(packed & 31);
            int t1 = 0;
            for (int b = 0; b < n && !t1; b++) if (mask & (1u << b)) t1 = b + 1;
            for (int x = 1; x <= n; x++) {
                if (mask & (1u << (x - 1))) continue;
                if (derange && x == i) continue;
                if (t3 != 0 && x > t3) continue;
                int nt2 = t2, nt3 = t3;
                if (t1 == 0 || x < t1) { /* pile 1: tails unchanged */ }
                else if (t2 == 0 || x < t2) { nt2 = x; }
                else { nt3 = x; }
                uint64_t nk = 1 + ((((uint64_t)(mask | (1u << (x - 1)))) << 10) | ((uint64_t)nt2 << 5) | (uint64_t)nt3);
                t_add(&nxt, nk, cnt);
            }
        }
        t_free(&cur); cur = nxt;
        fprintf(stderr, "step %2d: states=%zu cap=%zu\n", i, cur.n, cur.cap);
    }
    uint64_t total = 0;
    for (size_t j = 0; j < cur.cap; j++) if (cur.keys[j]) total += cur.vals[j];
    t_free(&cur);
    return total;
}

static int g_n; static uint64_t g_hits; static int g_arr[16];
static int lis_len(const int *a, int n) {
    int best = 0, dp[16];
    for (int j = 0; j < n; j++) {
        dp[j] = 1;
        for (int k = 0; k < j; k++) if (a[k] < a[j] && dp[k] + 1 > dp[j]) dp[j] = dp[k] + 1;
        if (dp[j] > best) best = dp[j];
    }
    return best;
}
static void rec(int i, uint32_t used) {
    if (i == g_n) {
        for (int j = 0; j < g_n; j++) if (g_arr[j] == j + 1) return;
        if (lis_len(g_arr, g_n) <= 3) g_hits++;
        return;
    }
    for (int x = 1; x <= g_n; x++) if (!(used & (1u << (x - 1)))) {
        g_arr[i] = x; rec(i + 1, used | (1u << (x - 1)));
    }
}
static uint64_t brute_count(int n) { g_n = n; g_hits = 0; rec(0, 0); return g_hits; }

int main(int argc, char **argv) {
    int nmax = (argc > 1) ? atoi(argv[1]) : 24;
    int bmax = (argc > 2) ? atoi(argv[2]) : 11;
    FILE *out = fopen("terms.csv", "w");
    fprintf(out, "n,der1234,lis3_total,brute\n"); fflush(out);
    double prev_r = -1.0; int mono = 1;
    for (int n = 1; n <= nmax; n++) {
        uint64_t a = dp_count(n, 1);
        uint64_t b = dp_count(n, 0);
        double r = (b == 0) ? 0.0 : (double)a / (double)b;
        if (n >= 2 && r < prev_r - 1e-12) mono = 0;
        prev_r = r;
        uint64_t br = (n <= bmax) ? brute_count(n) : 0;
        printf("%2d | der=%llu | lis3=%llu | ratio=%.6f | brute=%s%llu\n", n,
               (unsigned long long)a, (unsigned long long)b, r,
               (n <= bmax) ? "" : "-", (unsigned long long)br);
        fflush(stdout);
        if (a != br && n <= bmax) { printf("  MISMATCH brute at n=%d\n", n); fflush(stdout); }
        fprintf(out, "%d,%llu,%llu,%llu\n", n, (unsigned long long)a, (unsigned long long)b, (unsigned long long)br);
        fflush(out);
    }
    fprintf(out, "monotone,%d\n", mono); fclose(out);
    printf("ratio monotone (n>=2..%d): %s\n", nmax, mono ? "YES" : "NO");
    return 0;
}
