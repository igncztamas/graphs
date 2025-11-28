#include "control.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "graph.h"
#include "pathfinding.h"
#include "file_management.h"


//Reads 'l' amount of characters (+'\0') into a string, asks for new input if more or 0 characters were read before '\n' or if invalid characters were read
void user_input(int l, char* str)
{
    char buff[l+1];
    int c = getchar();
    int i = 0;
    int valid = 1;
    while ((char)c != '\n')
    {
        if (c > 126 || c < 32)
            valid = 0;
        else if (i < l)
            buff[i] = (char)c;
        c = getchar();
        i++;
    }
    buff[i] = '\0';
    if (i <= l && i > 0 && valid)
    {
        strcpy(str, buff);
        return;
    }
    else
    {
        printf("Invalid input\nTry again:\t");
        user_input(l, str);
    }
}

//Clear terminal screen
void clr()
{
    printf("\e[1;1H\e[2J");
}

//Prints the edges (and weights) of a node
static void print_rec_2(Edge* e, int w)
{
    if (e != NULL)
    {
        printf("%s", e->to->key);
        if (w)
            printf(":%i", e->weight);
        printf(";  ");
        print_rec_2(e->left, w);
        print_rec_2(e->right, w);
    }
}

//Prints the nodes of a graph, parameter is initially the root of a binary tree of nodes
void print(Node* n, int w)
{
    if (n != NULL)
    {
        printf("\n%s:\t", n->key);
        print_rec_2(n->edges, w);
        print(n->left, w);
        print(n->right, w);
    }
}

//Edit menu point to create a node
void edit_add_node(graphs_linked* active)
{
    char buff[KEYMAX+1];
    int r;
    printf("Node key:\t\t");
    user_input(KEYMAX, buff);
    r = add_node(active->graph, buff);
    if (r == 1)
        printf("Node already exists\n\n");
    else
        clr();
}

//Edit menu point to delete a node
void edit_del_node(graphs_linked* active)
{
    char buff[KEYMAX+1];
    int r;
    printf("Node key:\t\t");
    user_input(KEYMAX, buff);
    r = del_node(active->graph, buff);
    if (r == 2)
        printf("Node not found\n\n");
    else
        clr();
}

//Edit menu point to add an edge
void edit_add_edge(graphs_linked* active)
{
    char buff[KEYMAX+1]; char buff2[KEYMAX+1];
    int r;
    int weight;
    printf("From (node key):\t");
    user_input(KEYMAX, buff);
    printf("To (node key):\t\t");
    user_input(KEYMAX, buff2);
    if (active->graph->weighted)
    {
        printf( "Weight (integer > 0):\t");
        while (scanf("%i", &weight) == 0 || weight <= 0)
        {
            printf("Invalid input\nTry again:\t");
            while (getchar() != '\n')
                continue;
        }
        getchar();
    }
    else
        weight = 1;
    r = add_edge(active->graph, buff, buff2, weight);
    if (r == 1)
        printf("Edge already exists\n\n");
    else if (r == 2)
        printf("Node not found\n\n");
    else if (r == 4)
        printf("Invalid input\n\n");
    else
        clr();
}

//Edit menu point to delete an edge
void edit_del_edge(graphs_linked* active)
{
    char buff[KEYMAX+1]; char buff2[KEYMAX+1];
    int r;
    printf("From (node key):\t");
    user_input(KEYMAX, buff);
    printf("To (node key):\t\t");
    user_input(KEYMAX, buff2);
    r = del_edge(active->graph, buff, buff2);
    if (r == 2)
        printf("Node not found\n\n");
    else if (r == 3)
        printf("Edge not found\n\n");
    else if (r == 4)
        printf("Invalid input\n\n");
    else
        clr();
}

//Main menu point for creating a new graph
void main_new_graph(graphs_linked** list)
{
    char buff[KEYMAX+1];
    char c[1+1];
    printf("Title:\t\t");
    user_input(KEYMAX, buff);
    int valid = 1;
    for (graphs_linked* i = *list; i != NULL; i = i->next)
        if (strcmp(i->graph->title, buff) == 0)
        {
            valid = 0;
            break;
        }
    if (valid)
    {
        int d, w;
        printf("Directed? \ty/n\n\t\t");
        user_input(1, c);
        while(c[0] != 'y' && c[0] != 'n')
        {
            printf("Invalid input\nTry again:\t");
            user_input(1, c);
        }
            d = c[0] == 'y' ? 1 : 0;
        printf("Weighed? \ty/n\n\t\t");
        user_input(1, c);
        while(c[0] != 'y' && c[0] != 'n')
        {
            printf("Invalid input\nTry again:\t");
            user_input(1, c);
        }
            w = c[0] == 'y' ? 1 : 0;

        graphs_linked temp = {new_graph(buff, d, w), *list, NULL};
        *list = (graphs_linked*)malloc(sizeof(graphs_linked));
        **list = temp;
        if ((**list).next != NULL)
            (**list).next->prev = *list;
        clr();
    }
    else
        printf("Graph already exists\n\n");
}

//Main menu point for reading a graph from a file
void main_read(graphs_linked** list)
{
    char buff[KEYMAX+1];
    printf("File name (\"xyz.txt\"):\t");
    user_input(KEYMAX, buff);
    graphs_linked temp = {read_file(buff), *list, NULL};
    if (temp.graph != NULL)
    {
        int valid = 1;
        for (graphs_linked* i = *list; i != NULL; i = i->next)
            if (strcmp(i->graph->title, temp.graph->title) == 0)
            {
                valid = 0;
                break;
            }
        if (valid)
        {
            *list = (graphs_linked*)malloc(sizeof(graphs_linked));
            **list = temp;
            if ((**list).next != NULL)
                (**list).next->prev = *list;
            clr();
        }
        else
        {
            printf("Graph already exists\n\n");
            del_graph(temp.graph);
        }
    }
    else
        printf("File not found\n\n");
}

//Main menu point for deleting a graph
void main_del_graph(graphs_linked** list, graphs_linked** active)
{
    char buff[KEYMAX+1];
    printf("Graphs:\t");
    for (graphs_linked* i = *list; i != NULL; i = i->next)
        printf("%s; ", i->graph->title);
    printf("\nGraph title:\t");
    user_input(KEYMAX, buff);
    int valid = 0;
    for (graphs_linked* i = *list; i != NULL; i = i->next)
        if (strcmp(i->graph->title, buff) == 0)
        {
            if (i->prev != NULL)
                i->prev->next = i->next;
            else
                *list = i->next;
            if (i->next != NULL)
                i->next->prev = i->prev;
            if (*active == i)
                *active = NULL;
            del_graph(i->graph);
            free(i);
            valid = 1;
            break;
        }
    if (!valid)
        printf("Graph not found\n\n");
    else
        clr();
}

//Main menu point selecting an active graph
void main_pick_graph(graphs_linked* list, graphs_linked** active)
{
    char buff[KEYMAX+1];
    printf("Graphs:\t");
    for (graphs_linked* i = list; i != NULL; i = i->next)
        printf("%s; ", i->graph->title);
    printf("\nGraph title:\t");
    user_input(KEYMAX, buff);
    int valid = 0;
    for (graphs_linked* i = list; i != NULL; i = i->next)
        if (strcmp(i->graph->title, buff) == 0)
        {
            *active = i;
            valid = 1;
            break;
        }
    if (!valid)
        printf("Graph not found\n\n");
    else
        clr();
}

//Main menu point for pathfinding
void main_pathfinding(graphs_linked* active, Path** path)
{
    char buff[KEYMAX+1]; char buff2[KEYMAX+1];
    clr();
    printf("From (node key):\t");
    user_input(KEYMAX, buff);
    printf("To (node key):\t\t");
    user_input(KEYMAX, buff2);
    if (strcmp(buff, buff2) == 0)
    {
        printf("Invalid input\n\n");
        return;
    }
    *path = free_path(*path);
    *path = shortest(active->graph, buff, buff2);
    if (*path == NULL)
        printf("No path available\n\n");
    else
    {
        printf("%s", buff);
        for (int i = 0; i < (**path).lenght; i++)
            printf("->%s", (**path).edges[i]->to->key);
        printf("\n\n");
    }
}