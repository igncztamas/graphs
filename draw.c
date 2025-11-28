#include "draw.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#include "graph.h"
#include "pathfinding.h"


#define PI 3.14159265358979323846

//An x, y (double) coordinate
typedef struct coord
{
    double x, y;
} coord;

//Returns with a 2D normal vector pointing from coordinate 'a' to 'b'
//The two points must be different to avoid division by 0
static coord ab_normal(coord a, coord b)
{
    double d = sqrt(pow(b.x-a.x, 2) + pow(b.y-a.y, 2));
    double x = (b.x-a.x)/d;
    double y= (b.y-a.y)/d;

    return (coord){x, y};
}

//Linked list of nodes numbered from 0
typedef struct id_list
{
    Node* node;
    int id;

    struct id_list* next;
} id_list;

//Used as a parameter between functions
typedef struct draw_data
{
    double r; //radius
    int max_w, node_counter; //max weight; number of nodes
    FILE* f; //file pointer
    id_list** list; //id list
} draw_data;

//Returns the id of a node in the list
static int get_node_id(Node* n, id_list* list)
{
    for(id_list* i = list; i != NULL; i = i->next)
        if (i->node == n)
            return i->id;
    return -1;
}

//A recursive part of 'build', gets the maximum weight from a node's edges
static int max_weight(Edge* e, int max)
{
    if (e != NULL)
    {
        max = (e->weight > max) || (max == -1) ? e->weight : max;

        int m_left = max_weight(e->left, max);
        int m_right = max_weight(e->right, max);

        return m_left > m_right ? m_left : m_right;
    }
    else
        return max;
}

//Recursively fills 'id_list', finds the total number of nodes and the maximum weight in the graph
static int build(Node* n, draw_data* data)
{
    if (n != NULL)
    {
        int id = data->node_counter++;
        id_list* temp = *data->list;
        *data->list = (id_list*)malloc(sizeof(id_list));
        **data->list = (id_list){n, id, temp};

        data->max_w = max_weight(n->edges, data->max_w);

        int m_left = build(n->left, data);
        int m_right = build(n->right, data);

        return m_left > m_right ? m_left : m_right;
    }
    else
        return data->max_w;
}

//Recursively draws the edges of a node
static void draw_edges(Edge* e, draw_data* data, Path* path, coord a)
{
    if (e != NULL)
    {
        double r = data->r;
        int max_w = data->max_w;
        double t = get_node_id(e->to, *data->list) * PI*2.0 / data->node_counter;
        coord b = {cos(t)*(200-r)+200, sin(t)*(200-r)+200};
        coord ab = ab_normal(a, b);
        coord ba = {-ab.x, -ab.y};
        coord abn = {-ab.y, ab.x};
        double width = 40.0 / (pow((double)data->node_counter, 1.2)) / (1 + 2.0 * (double)e->weight / max_w);

        char* c = "white";
        if (path != NULL)
        {
            for (int i = 0; i < path->lenght; i++)
                if (path->edges[i] == e)
                {
                    c = "red";
                    break;
                }
        }

        fprintf(data->f, "\t<line x1=\"%lf\" y1=\"%lf\" x2= \"%lf\" y2=\"%lf\" stroke=\"%s\" stroke-width=\"%lf\" />\n", a.x + r*1.2*ab.x + width*2.0*abn.x,   a.y + r*1.2*ab.y + width*2.0*abn.y,   b.x + r*1.2*ba.x + width*2.0*abn.x,   b.y + r*1.2*ba.y + width*2.0*abn.y,   c,   width);
        fprintf(data->f, "\t<polygon points=\"%lf,%lf %lf,%lf %lf,%lf\" fill=\"%s\"/>\n", b.x + r*ba.x + width*2.0*abn.x,   b.y + r*ba.y + width*2.0*abn.y,   b.x + r*1.4*ba.x + width*3.2*abn.x,   b.y + r*1.4*ba.y + width*3.2*abn.y,   b.x + r*1.4*ba.x + width*0.8*abn.x,   b.y + r*1.4*ba.y + width*0.8*abn.y,   c);

        draw_edges(e->left, data, path, a);
        draw_edges(e->right, data, path, a);
    }
}

//Recursive part of 'draw'
static void draw_rec(Node* n, draw_data* data, Path* path)
{
    if (n != NULL)
    {
        double t = get_node_id(n, *data->list) * PI*2.0 / data->node_counter;
        coord a = {cos(t)*(200 - data->r) + 200, sin(t)*(200 - data->r) + 200};

        fprintf(data->f, "\t<circle cx=\"%lf\" cy=\"%lf\" r=\"%lf\" fill=\"white\"/>\n", a.x, a.y, data->r);
        double font = 1.5 * data->r / (pow((double)strlen(n->key), 0.75));
        fprintf(data->f, "\t<text x=\"%lf\" y=\"%lf\" font-size=\"%lf\" text-anchor=\"middle\" fill=\"black\">%s</text>\n", a.x, a.y + font/3.0, font, n->key);

        draw_edges(n->edges, data, path, a);

        draw_rec(n->left, data, path);
        draw_rec(n->right, data, path);
    }
}

//Draws a graph in an .svg file, also displays a path if the parameter is not NULL
void draw(Graph* graph, Path* path)
{
    FILE *f;
    char filename[strlen(graph->title) + 5];
    f = fopen(strcat(strcpy(filename, graph->title), ".svg"), "w");

    fprintf(f,"<svg width=\"%i\" height=\"%i\" xmlns=\"http://www.w3.org/2000/svg\" version=\"1.1\">\n", 400, 400);

    fprintf(f, "\t<circle cx=\"%i\" cy=\"%i\" r=\"%i\"/>\n", 200, 200, 200);

    id_list* list = NULL;
    draw_data data = {150.0, -1, 0, f, &list};

    data.max_w = build(graph->nodes, &data);
    if (data.node_counter != 0)
        data.r /= data.node_counter;
    draw_rec(graph->nodes, &data, path);

    fprintf(f,"</svg>");

    fclose(f);

    //free list
    while (list != NULL)
    {
        id_list* temp = list;
        list = list->next;
        free(temp);
    }
}
