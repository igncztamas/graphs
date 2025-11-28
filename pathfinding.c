#include "pathfinding.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "graph.h"


struct point;
struct sorted;

//One point, meaning one node in the graph, stores additional data for it that the pathfinding function needs, works as a binary tree
typedef struct point
{
    int cost; //cost of traveling from 'a' to the point
    Node* node; //the node;
    Edge* edge_to; //the edge leading here
    struct point* from; //the previous point in a path

    struct sorted* sorted_address; //shows where in the sorted list this node takes place (if it does)

    struct point* left,* right;
} point;

//Linked list of points
typedef struct sorted
{
    point* point;

    struct sorted* next,* prev;
} sorted;

//Frees the tree of points
static void free_points(point* p)
{
    if (p != NULL)
    {
        free_points(p->left);
        free_points(p->right);
        if (p->sorted_address != NULL)
            free(p->sorted_address);
        free(p);
    }
}

//Finds where a point containing the given node would be in the tree if it existed
static point** node_to_point(point** p, Node* n)
{
    while (*p != NULL)
    {
        int cmp = strcmp((*p)->node->key, n->key);
        if (cmp > 0)
            p = &((*p)->left);
        else if (cmp < 0)
            p = &((*p)->right);
        else
            break;
    }
    return p;
}

//Recursive function handling the edges of an explored node
static void edges(Edge* e, point* from, sorted** sorted_list, point** points)
{
    if (e != NULL)
    {
        point** p_ptr = node_to_point(points, e->to);
        point* p = *p_ptr;

        //add a new point
        if (p == NULL)
        {
            *p_ptr = (point*)malloc(sizeof(point));
            **p_ptr = (point){from->cost + e->weight, e->to, e, from, NULL, NULL, NULL};
            p = *p_ptr;

            sorted* sorted_next = *sorted_list;
            *sorted_list = (sorted*)malloc(sizeof(sorted));
            **sorted_list = (sorted){p, sorted_next, NULL};

            if (sorted_next != NULL)
                sorted_next->prev = *sorted_list;
            p->sorted_address = *sorted_list;
        }
        //new path to a point
        else if (p->cost > from->cost + e->weight)
        {
            p->cost = from->cost + e->weight;
            p->from = from;
            p->edge_to = e;

            //move the point to the beginning of the sorted list
            sorted* s = p->sorted_address;
            if (s->prev != NULL)
            {
                if (s->next != NULL)
                    s->next->prev = s->prev;
                s->prev->next = s->next;

                s->next = *sorted_list;
                s->prev = NULL;
                s->next->prev = s;

                *sorted_list = s;
            }
        }
        //sort the added/modified point in the list
        if (*sorted_list != NULL)
        {
            sorted* i = *sorted_list;
            while (i->next != NULL  &&  i->point->cost > i->next->point->cost)
            {
                sorted* nxt = i->next;

                i->next = nxt->next;
                if (i->next != NULL)
                    i->next->prev = i;

                nxt->prev = i->prev;
                if (nxt->prev != NULL)
                    nxt->prev->next = nxt;
                else
                    *sorted_list = nxt;

                i->prev = nxt;
                
                nxt->next = i;
            }
        }

        edges(e->left, from, sorted_list, points);
        edges(e->right, from, sorted_list, points);
    }
}

//Pathfinding based on Dijkstra's algorithm, takes a graph and the keys of 2 nodes, returns a struct with the edges to follow in order to get from node 'a' to 'b'
//The returned path needs to be freed
Path* shortest(Graph* graph, char* a_key, char* b_key)
{
    Node* a = *get_node(graph, a_key);
    Node* b = *get_node(graph, b_key);

    if (b == NULL || a == NULL || a == b)
        return NULL; //node not found (or they're the same)

    point* points = (point*)malloc(sizeof(point));
    *points = (point){0, a, NULL, NULL, NULL, NULL};

    sorted* sorted_list = (sorted*)malloc(sizeof(sorted));
    *sorted_list = (sorted){points, NULL, NULL};

    //search runs until either the node has been found or all accessible nodes have been explored
    while (sorted_list != NULL && sorted_list->point->node != b)
    {
        sorted* temp = sorted_list;
        sorted_list = sorted_list->next;
        if (sorted_list != NULL)
            sorted_list->prev = NULL;
        temp->point->sorted_address = NULL;
        edges(temp->point->node->edges, temp->point, &sorted_list, &points);
        free(temp);
    }

    Path* r;
    if (sorted_list == NULL)
        r = NULL; //no path
    else
    {   //retrace the path
        r = (Path*)malloc(sizeof(Path));

        int l = 0;
        for (point* n = *node_to_point(&points, b); n->node != a; n = n->from)
            l++;

        *r = (Path){l, (Edge**)malloc(l * sizeof(Edge*))};

        for (point* n = *node_to_point(&points, b); n->node != a; n = n->from)
            r->edges[--l] = n->edge_to;
    }

    //free points and list
    free_points(points);

    return r; //returned path
}

//Frees the path passed to it (if it's not NULL) and returns NULL
Path* free_path(Path* path)
{
    if (path != NULL)
    {
        free(path->edges);
        free(path);
    }

    return NULL;
}