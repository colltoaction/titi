#define _GNU_SOURCE
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

typedef struct {
    int u, v;
    double w;
} Edge;

typedef struct {
    int parent;
    int rank;
} DSU;

static inline double now_sec(void) {
    return (double)clock() / CLOCKS_PER_SEC;
}

static inline int dsu_find(DSU *d, int x) {
    while (d[x].parent != x) {
        d[x].parent = d[d[x].parent].parent;
        x = d[x].parent;
    }
    return x;
}

static inline void dsu_union(DSU *d, int a, int b) {
    a = dsu_find(d, a);
    b = dsu_find(d, b);
    if (a == b) return;
    if (d[a].rank < d[b].rank) d[a].parent = b;
    else if (d[b].rank < d[a].rank) d[b].parent = a;
    else { d[b].parent = a; d[a].rank++; }
}

static int edge_cmp(const void *a, const void *b) {
    double w = ((Edge*)a)->w - ((Edge*)b)->w;
    return (w < 0) ? -1 : (w > 0);
}

static void build_random_points(double *x, double *y, int n) {
    for (int i = 0; i < n; i++) {
        x[i] = (double)rand() / RAND_MAX;
        y[i] = (double)rand() / RAND_MAX;
    }
}

int main(void) {
    int N = 5000; // modify freely
    long long max_edges = (long long)N*(N-1)/2;

    printf("Kruskal benchmark\n");
    printf("N = %d points, edges = %lld\n", N, max_edges);

    size_t edge_bytes = max_edges * sizeof(Edge);
    size_t coord_bytes = N * sizeof(double) * 2;
    size_t dsu_bytes = N * sizeof(DSU);

    printf("Memory footprint:\n");
    printf("  edges = %.2f MB\n", edge_bytes / (1024.0*1024.0));
    printf("  coords = %.2f KB\n", coord_bytes / 1024.0);
    printf("  dsu    = %.2f KB\n\n", dsu_bytes / 1024.0);

    double *xs = malloc(sizeof(double)*N);
    double *ys = malloc(sizeof(double)*N);
    Edge *edges = malloc(sizeof(Edge)*max_edges);
    DSU *dsu = malloc(sizeof(DSU)*N);

    srand(12345);
    build_random_points(xs, ys, N);

    double t0 = now_sec();

    long long m = 0;
    for (int i = 0; i < N; i++)
        for (int j = i+1; j < N; j++) {
            double dx = xs[i] - xs[j];
            double dy = ys[i] - ys[j];
            edges[m++] = (Edge){i, j, sqrt(dx*dx + dy*dy)};
        }

    double t1 = now_sec();
    qsort(edges, m, sizeof(Edge), edge_cmp);
    double t2 = now_sec();

    for (int i = 0; i < N; i++) dsu[i] = (DSU){i, 0};

    double total = 0.0;
    int count = 0;

    for (long long i = 0; i < m && count < N - 1; i++) {
        if (dsu_find(dsu, edges[i].u) != dsu_find(dsu, edges[i].v)) {
            total += edges[i].w;
            dsu_union(dsu, edges[i].u, edges[i].v);
            count++;
        }
    }

    double t3 = now_sec();

    printf("Results:\n");
    printf("  build        = %8.4f sec\n", t1 - t0);
    printf("  sort         = %8.4f sec\n", t2 - t1);
    printf("  union/find   = %8.4f sec\n", t3 - t2);
    printf("  total        = %8.4f sec\n", t3 - t0);
    printf("  MST weight   = %.6f\n", total);
    printf("  edges taken  = %d\n", count);

    free(xs); free(ys); free(edges); free(dsu);
    return 0;
}
