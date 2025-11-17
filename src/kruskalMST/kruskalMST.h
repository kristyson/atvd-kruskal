#include "../grafo/grafo.h"

extern Aresta mst[MAX_VERTICES * MAX_VERTICES];

void mst_kruskal(Grafo *grafo, Aresta* edges);
void printMST();