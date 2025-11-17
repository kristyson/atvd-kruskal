#include "set.h"
#include <stdbool.h>
#include "../grafo/grafo.h"

int parent[MAX_VERTICES];
int rank[MAX_VERTICES];

void make_set() {
    for (int i = 0; i < MAX_VERTICES; ++i) {
        parent[i] = i;
        rank[i] = 0;
    }
}

int find_set(int x) {
    if (parent[x] != x)
        parent[x] = find_set(parent[x]);
    return parent[x];
}

bool union_sets(int x, int y) {
    x = find_set(x);
    y = find_set(y);
    if (x == y) return false;

    if (rank[x] < rank[y]) {
        parent[x] = y;
    } else if (rank[x] > rank[y]) {
        parent[y] = x;
    } else {
        parent[y] = x;
        rank[x]++;
    }
    return true;
}