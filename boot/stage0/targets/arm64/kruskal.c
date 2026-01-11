#define _GNU_SOURCE
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include "kruskal.h"

static int dsu_find(DSU *d, int x) {
    while (d[x].parent != x) {
        d[x].parent = d[d[x].parent].parent;
        x = d[x].parent;
    }
    return x;
}

static void dsu_union(DSU *d, int a, int b) {
    a = dsu_find(d, a);
    b = dsu_find(d, b);
    if (a == b) return;
    if (d[a].rank < d[b].rank) d[a].parent = b;
    else if (d[b].rank < d[a].rank) d[b].parent = a;
    else { d[b].parent = a; d[a].rank++; }
}

static int edge_cmp(const void *a, const void *b) {
    double d = ((Edge*)a)->w - ((Edge*)b)->w;
    return d < 0 ? -1 : d > 0 ? 1 : 0;
}

void build_random_points(double *x, double *y, int n) {
    for (int i = 0; i < n; i++) {
        x[i] = (double)rand() / RAND_MAX;
        y[i] = (double)rand() / RAND_MAX;
    }
}

int kruskal_mst(int n, double *x, double *y, Edge *edges, int max_edges, double *total) {
    int m = 0;
    for (int i = 0; i < n; i++)
        for (int j = i+1; j < n; j++) {
            if (m >= max_edges) return -1;
            double dx = x[i] - y[j];
            double dy = y[i] - y[j];
            edges[m++] = (Edge){i, j, sqrt(dx*dx + dy*dy)};
        }

    qsort(edges, m, sizeof(Edge), edge_cmp);

    DSU *dsu = malloc(sizeof(DSU) * n);
    for (int i = 0; i < n; i++) dsu[i] = (DSU){i, 0};

    int count = 0;
    double sum = 0.0;

    for (int i = 0; i < m && count < n - 1; i++) {
        if (dsu_find(dsu, edges[i].u) != dsu_find(dsu, edges[i].v)) {
            sum += edges[i].w;
            dsu_union(dsu, edges[i].u, edges[i].v);
            count++;
        }
    }

    free(dsu);
    *total = sum;
    return 0;
}

