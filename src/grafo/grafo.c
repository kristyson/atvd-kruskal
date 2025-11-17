#include "grafo.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#define MAX_EDGES ((MAX_VERTICES * (MAX_VERTICES - 1)) / 2)

/*
 * Inicializa o grafo:
 *  edge[i][j] = false
 *  edge_weight[i][j] = -1
 */
Grafo * init_graph() {
    Grafo *g = (Grafo *) malloc(sizeof(Grafo));
    if (!g) return NULL;

    for (int i = 0; i < MAX_VERTICES; ++i) {
        for (int j = 0; j < MAX_VERTICES; ++j) {
            g->edge[i][j] = false;
            g->edge_weight[i][j] = -1;
        }
    }
    return g;
}

/*
 * Adiciona aresta não-direcionada com peso
 */
bool addWeightedEdge(Grafo *grafo, int source, int destination, int weight) {
    if (!grafo) return false;
    if (source < 0 || source >= MAX_VERTICES) return false;
    if (destination < 0 || destination >= MAX_VERTICES) return false;

    grafo->edge[source][destination] = true;
    grafo->edge[destination][source] = true;

    grafo->edge_weight[source][destination] = weight;
    grafo->edge_weight[destination][source] = weight;

    return true;
}

/*
 * Gera vetor de arestas:
 *  - apenas i < j (grafo não-direcionado)
 *  - posições sem aresta recebem weight = -1
 *  - último elemento é sentinel: source = -1
 */
Aresta* fillEdges(Grafo *grafo) {
    if (!grafo) return NULL;

    int count = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = i + 1; j < MAX_VERTICES; j++) {
            if (grafo->edge[i][j]) {
                count++;
            }
        }
    }

    Aresta *edges = calloc(count + 1, sizeof(Aresta));
    if (!edges) return NULL;

    int k = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = i + 1; j < MAX_VERTICES; j++) {
            if (!grafo->edge[i][j]) {
                continue;
            }

            edges[k].source = i;
            edges[k].destination = j;
            edges[k].weight = grafo->edge_weight[i][j];
            k++;
        }
    }

    edges[k].source = -1;
    edges[k].destination = -1;
    edges[k].weight = -1;

    return edges;
}



int compareEdges(const void *a, const void *b) {
    const Aresta *ea = (const Aresta *)a;
    const Aresta *eb = (const Aresta *)b;

    // Invalid edges go to the end
    if (ea->weight == -1 && eb->weight == -1) return 0;
    if (ea->weight == -1) return 1;
    if (eb->weight == -1) return -1;

    // Primary: sort by weight ascending
    if (ea->weight < eb->weight) return -1;
    if (ea->weight > eb->weight) return 1;

    // Secondary: when weights are equal, sort by source ascending
    if (ea->source < eb->source) return -1;
    if (ea->source > eb->source) return 1;

    // Tertiary: when sources are equal, sort by destination ascending
    if (ea->destination < eb->destination) return -1;
    if (ea->destination > eb->destination) return 1;

    return 0;
}




/*
 * Ordena apenas até o sentinel (source == -1)
 */
void sortEdges(Aresta *edges) {
    if (!edges) return;

    int total = 0;
    while (total < MAX_EDGES && edges[total].source != -1) {
        total++;
    }

    qsort(edges, total, sizeof(Aresta), compareEdges);
}




/*
 * Libera memória de grafo e vetor de arestas (se não for NULL)
 */
void destroyGraph(Grafo *grafo, Aresta* edges) {
    if (edges) free(edges);
    if (grafo) free(grafo);
}