#include <stdbool.h>

#define MAX_VERTICES 6

typedef struct {
    bool edge[MAX_VERTICES][MAX_VERTICES];
    int edge_weight[MAX_VERTICES][MAX_VERTICES];
} Grafo;

typedef struct {
    int source, destination;
    int weight;
} Aresta;

Grafo * init_graph();
bool addWeightedEdge(Grafo *grafo, int source, int destination, int weight);
Aresta* fillEdges(Grafo *grafo);
void sortEdges(Aresta *edges);
int compareEdges(const void *a, const void *b);
void destroyGraph(Grafo *grafo, Aresta* edges);