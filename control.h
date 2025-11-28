#ifndef CTRL
#define CTRL

#include "graph.h"
#include "pathfinding.h"

//Linked list of graphs, linked both ways
typedef struct graphs_linked
{
    Graph* graph;

    struct graphs_linked* next;
    struct graphs_linked* prev;
} graphs_linked;

void user_input(int l, char* str);
void clr();

void print(Node* n, int w);
void edit_add_node(graphs_linked* active);
void edit_del_node(graphs_linked* active);
void edit_add_edge(graphs_linked* active);
void edit_del_edge(graphs_linked* active);

void main_new_graph(graphs_linked** list);
void main_read(graphs_linked** list);
void main_del_graph(graphs_linked** list, graphs_linked** active);
void main_pick_graph(graphs_linked* list, graphs_linked** active);
void main_pathfinding(graphs_linked* active, Path** path);


#endif