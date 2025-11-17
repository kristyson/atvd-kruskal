#include "kruskalMST.h"
#include <stdio.h>
#include <stdlib.h>
#include "../set/set.h"

Aresta mst[MAX_VERTICES * MAX_VERTICES];
int mst_count = 0;

void mst_kruskal(Grafo *grafo, Aresta* edges) {
    make_set();
    mst_count = 0;

    int total = MAX_VERTICES * MAX_VERTICES;

    for (int i = 0; i < total && mst_count < MAX_VERTICES - 1; i++) {
        if (edges[i].weight == -1) {
            continue;
        }

        int u = edges[i].source;
        int v = edges[i].destination;

        // Try processing all edges regardless of direction
        int set_u = find_set(u);
        int set_v = find_set(v);

        if (set_u != set_v) {
            // Always store with smaller vertex first for consistency
            if (u < v) {
                mst[mst_count].source = u;
                mst[mst_count].destination = v;
            } else {
                mst[mst_count].source = v;
                mst[mst_count].destination = u;
            }
            mst[mst_count].weight = edges[i].weight;
            mst_count++;
            union_sets(set_u, set_v);
        }
    }
}




void printMST() {
    if (mst_count == 0) {
        printf("MST vazia (nenhuma aresta selecionada).\n");
        return;
    }

    int soma = 0;
    printf("MST (%d arestas):\n", mst_count);
    for (int i = 0; i < mst_count; ++i) {
        printf("  %d -- %d  (peso %d)\n",
               mst[i].source,
               mst[i].destination,
               mst[i].weight);
        soma += mst[i].weight;
    }
    printf("Peso total da MST: %d\n", soma);
}