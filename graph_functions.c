#include "graph.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>


//Creates and returns a new graph with the title passed to the function, it can be directed or weighed based on parameters 'd' and 'w' (0/1)
//The created graph needs to be freed
Graph* new_graph(char* title, int d, int w)
{
    char* t = (char*)malloc(strlen(title)+1);
    Graph* r = malloc(sizeof(Graph));
    *r = (Graph){strcpy(t, title), d, w, 0, NULL};

    return r;
}

//Returns the address of where a node would be in the graph's tree if it exists based on a string parameter 'key', (if it doesn't exist the value of the return pointer is NULL)
Node** get_node(Graph* graph, char* key)
{
    Node** n = &graph->nodes;
    for (Node* temp = *n; temp != NULL; temp = *n)
    {
        int cmp = strcmp(temp->key, key);
        if (cmp > 0)
            n = &temp->left;
        else if (cmp < 0)
            n = &temp->right;
        else
            break;
    }

    return n;
}

//Adds a new node to the graph thats passed to the function, its key being the parameter 'key'
int add_node(Graph* graph, char* key)
{
    Node** p = get_node(graph, key);
    if (*p != NULL)
        return 1; //already exists
    else
    {
        char* k = (char*)malloc(strlen(key)+1);
        *p = (Node*)malloc(sizeof(Node));
        **p = (Node){strcpy(k, key), NULL, NULL, NULL};
        graph->size++;

        return 0;
    }
}

//A recursive part of del_node, deletes a node's edges
static void del_node_rec_1(Graph* graph, Edge* e, char* n_key)
{
    if (e != NULL)
    {
        del_node_rec_1(graph, e->left, n_key);
        del_node_rec_1(graph, e->right, n_key);
        del_edge(graph, n_key, e->to->key);
    }
}

//A recursive part of del_node, deletes edges pointing to a node if they exist
static void del_node_rec_2(Graph* graph, Node* n, char* to)
{
    if (n != NULL)
    {
        del_node_rec_2(graph, n->left, to);
        del_node_rec_2(graph, n->right, to);
        del_edge(graph, n->key, to);
    }
}

//Deletes the node with the specified key from a graph along with the edges it's part of
int del_node(Graph* graph, char* key)
{
    Node** n = get_node(graph, key);
    if (*n == NULL)
        return 2; //node not found

    Node* temp = *n;
    Node* left = temp->left;
    Node* right = temp->right;
    Node* new;
    if (left == NULL && right == NULL)
        new = NULL;
    else if (left == NULL)
        new = right;
    else
    {   
        new = left;
        Node** prev = &temp->left;
        while (new->right != NULL)
        {
            prev = &new->right;
            new = new->right;
        }
        *prev = new->left;
        new->left = temp->left;
        new->right = temp->right;
    }

    del_node_rec_1(graph, temp->edges, temp->key);
    if (graph->directed)
        del_node_rec_2(graph, graph->nodes, temp->key);

    *n = new;
    free(temp->key);
    free(temp);
    graph->size--;

    return 0;
}

//Returns the address of where an edge would be in a node's tree if it exists, (if it doesn't exist the value of the return pointer is NULL)
static Edge** get_edge(Node* n, char* key)
{
    Edge** e = &n->edges;
    for (Edge* temp = *e; temp != NULL; temp = *e)
    {
        int cmp = strcmp(temp->to->key, key);
        if (cmp > 0)
            e = &temp->left;
        else if (cmp < 0)
            e = &temp->right;
        else
            break;
    }

    return e;
}

//Adds a new edge to the graph that's passed to the function from the node with key 'a_key' to the node 'b_key' with the given weight
//If the graph is undirected it is added both ways, if it is weighed and the edge exists its weight is changed to the new value
int add_edge(Graph* graph, char* a_key, char* b_key, int weight)
{
    Node** a = get_node(graph, a_key);
    Node** b = get_node(graph, b_key);
    if (*a == NULL || *b == NULL)
        return 2; //node not found
    else if (a == b)
        return 4; //nodes are the same
    
    Edge** e = get_edge(*a, b_key);
    Edge* temp = *e;
    if (temp != NULL)
    {
        if (graph->weighted && temp->weight != weight)
        {
            temp->weight = weight;
            return 0;
        }
        else
            return 1; //edge already exists (with the same weight)
    }
    else
    {
        *e = (Edge*)malloc(sizeof(Edge));
        **e = (Edge){weight, *b, NULL, NULL};
        if (!graph->directed)
            add_edge(graph, b_key, a_key, weight);
        return 0;
    }
}

//Deletes the edge from node 'a_key' to node 'b_key' in the graph passed to the function, if it's undirected both ways are deleted
int del_edge(Graph* graph, char* a_key, char* b_key)
{
    Node** a = get_node(graph, a_key);
    Node** b = get_node(graph, b_key);
    if (*a == NULL || *b == NULL)
        return 2; //node not found
    else if (a == b)
        return 4; //nodes are the same

    Edge** e = get_edge(*a, b_key);
    if (*e == NULL)
        return 3; //edge not found

    Edge* temp = *e;
    Edge* left = temp->left;
    Edge* right = temp->right;
    Edge* new;
    if (left == NULL && right == NULL)
        new = NULL;
    else if (left == NULL)
        new = right;
    else
    {   
        new = left;
        Edge** prev = &temp->left;
        while (new->right != NULL)
        {
            prev = &new->right;
            new = new->right;
        }
        *prev = new->left;
        new->left = temp->left;
        new->right = temp->right;
    }

    *e = new;
    free(temp);
    if (!graph->directed)
        del_edge(graph, b_key, a_key);

    return 0;
}

//Recursive part of del_graph, deletes a graph's nodes
static void del_graph_rec(Graph* graph, Node* n)
{
    if (n != NULL)
    {
        del_graph_rec(graph, n->left);
        del_graph_rec(graph, n->right);
        del_node(graph, n->key);
    }
}

//Frees a graph along with all its internals
void del_graph(Graph* graph)
{
    del_graph_rec(graph, graph->nodes);
    free(graph->title);
    free(graph);
}