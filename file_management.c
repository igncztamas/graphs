#include "file_management.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "graph.h"


//Represents the next expected value while reading a file
typedef enum next
{
    node, edge, weight
} next;

//Creating nodes (from file)
static void nodes(FILE* f, Graph* graph)
{
    next n = node;
    int c;
    int len = 0;
    char buff[KEYMAX];
    while ((c = fgetc(f)) != EOF)
    {
        switch ((char)c)
        {
            case '\n':
                buff[len] = '\0';
                add_node(graph, buff);
                n = node;
                len = 0;
            break;
            case '\t':
                n = edge;
            break;
            default:
                if (n == node)
                    buff[len++] = (char)c;
            break;
        }
    }
    buff[len] = '\0';
    add_node(graph, buff);
}

//Creating edges (from file)
static void edges(FILE* f, Graph* graph)
{
    next n = node;
    int c;
    int len = 0;
    char buff[KEYMAX];
    char node_str[KEYMAX];
    char edge_str[KEYMAX];
    while (fgetc(f) != '\n')
        continue;
    while ((c = fgetc(f)) != EOF)
    {
        if ((char)c == '\n' || (char)c == '\t')
        {
            buff[len] = '\0';
            int weight_num;
            switch (n)
            {
                case node:
                    strcpy(node_str, buff);
                break;
                case edge:
                    strcpy(edge_str, buff);
                    if (!graph->weighted)
                            add_edge(graph, node_str, edge_str, 1);
                break;
                case weight:
                    weight_num = 0;
                    for (int i = 0; i < len; i++)
                        weight_num = weight_num*10 + (int)buff[i]-48;
                    add_edge(graph, node_str, edge_str, weight_num);
                break;
            }
            len = 0;

            if ((char)c == '\n')
                n = node;
            else if ((char)c == '\t')
            {
                if (graph->weighted)
                    n = n == edge ? weight : edge;
                else
                    n = edge;
            }
        }
        else
            buff[len++] = (char)c;
    }
}

//Returns with a graph read from a text file in the program's data format, if it exists
//The created graph needs to be freed
/*format
    graph title (string)    \t      directed (0/1)          \t      weighed (0/1)
    node-1 (string)         \t      neighbor-1 (string)     \t      -optionally- weight-1 (int)     \t  neighbor-2  \t  weight-2 ...
    node-2 ...
*/
Graph* read_file(char file[])
{
    FILE *f;
    f = fopen(file, "r");

    if (f == NULL)
        return NULL; //file not found

    int d, w;
    char title_str[KEYMAX];
    char buff[KEYMAX + 4];

    fgets(buff, KEYMAX + 4, f);
    sscanf(buff, "%s\t%i\t%i", title_str, &d, &w);
    Graph* graph = new_graph(title_str, d, w);

    nodes(f, graph);
    rewind(f);
    edges(f, graph);

    fclose(f);

    return graph;
}

//Recursive part of 'save', prints edges (and weights)
static void save_rec_2(Edge* e, FILE* f, int w)
{
    if (e != NULL)
    {
        fprintf(f, "\t%s", e->to->key);
        if (w)
            fprintf(f, "\t%i", e->weight);
        save_rec_2(e->left, f, w);
        save_rec_2(e->right, f, w);
    }
}

//Recursive part of 'save', prints nodes (and calls save_rec_2)
static void save_rec(Node* n, FILE* f, int w)
{
    if (n != NULL)
    {
        fprintf(f, "\n%s", n->key);
        save_rec_2(n->edges, f, w);
        save_rec(n->left, f, w);
        save_rec(n->right, f, w);
    }
}

//Saves a graph to a .txt file
void save(Graph* graph)
{
    FILE* f;
    char filename[strlen(graph->title) + 5];
    f = fopen(strcat(strcpy(filename, graph->title), ".txt"), "w");

    fprintf(f, "%s\t%i\t%i", graph->title, graph->directed, graph->weighted);
    
    save_rec(graph->nodes, f, graph->weighted);

    fclose(f);
}