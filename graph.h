#ifndef GRAPH
#define GRAPH

#define KEYMAX 32 //lenght of the longest node keys and graph titles the program handles

struct Node;
struct Edge;
struct Graph;

//One node of a graph, contains the (string) key it was created under, a binary tree of edges and the children of the node in the tree of the graph
typedef struct Node
{
    char* key;
    struct Edge* edges;
    
    struct Node* left,* right;
} Node;

//One edge of a node, contains a weight, the node it points to and the children of the edge in the tree of the parent node
typedef struct Edge
{
    int weight;
    struct Node* to;

    struct Edge* left,* right;
} Edge;

//A graph, contains a (string) title, whether it's directed and weighed (0/1) and a binary tree of nodes
typedef struct Graph
{
    char* title;
    int directed, weighted;
    int size;
    Node* nodes;
} Graph;

Graph* new_graph(char* title, int d, int w);
Node** get_node(Graph* graph, char* key);
int add_node(Graph* graph, char* key);
int del_node(Graph* graph, char* key);
int add_edge(Graph* graph, char* a_key, char* b_key, int weight);
int del_edge(Graph* graph, char* a_key, char* b_key);
void del_graph(Graph* graph);

#endif