#include <stdbool.h>

extern int parent[6];

void make_set();
int find_set(int x);
bool union_sets(int x, int y);