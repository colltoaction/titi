#ifndef KRUSKAL_H
#define KRUSKAL_H

typedef struct {
    int u, v;
    double w;
} Edge;

typedef struct {
    int parent;
    int rank;
} DSU;

void build_random_points(double *x, double *y, int n);
int kruskal_mst(int n, double *x, double *y, Edge *edges, int max_edges, double *total);

#endif
