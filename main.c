#include "control.h"

#include <stdlib.h>
#include <stdio.h>

#include "graph.h"
#include "file_management.h"
#include "pathfinding.h"
#include "draw.h"


//Console menu to edit graphs, parameter is the list element containing the edited graph
//Returns 1 if the program should leave this menu and 0 if it should repeat it
static int edit_menu(graphs_linked* active)
{
    printf("Add node\t1\nDelete node\t2\nAdd edge\t3\nDelete edge\t4\nPrint\t\t5\n\nBack\t\t0\n");

    printf("\nChoice:\t\t");
    char c[1+1];
    user_input(1, c);
    clr();

    switch (c[0])
    {
        case '1'://add node
            edit_add_node(active);
        break;
        case '2'://delete node
            edit_del_node(active);
        break;
        case '3'://add edge
            edit_add_edge(active);
        break;
        case '4'://delete edge
            edit_del_edge(active);
        break;
        case '5'://print
            clr();
            print(active->graph->nodes, active->graph->weighted);
            printf("\n\n");
        break;
        case '0'://back
            return 1;
        break;
        default://invalid choice
            printf("Invalid input\n\n");
        break;
    }

    return 0;
}

//Main function, stores the list of graphs, displays menus and takes input
int main()
{
    graphs_linked* list = NULL;
    graphs_linked* active = NULL;
    Path* path = NULL;
    int exit = 0;
    while (!exit)
    {
        printf("New graph\t1\nRead from file\t2\n");
        if (list != NULL)
            printf("Delete graph\t3\nPick graph\t4\n");
        if (active != NULL)
            printf("\nActive: %s\nSave graph\t5\nDraw graph\t6\nFind path\t7\nEdit\t\t8\n", active->graph->title);
        printf("\nExit\t\t0\n");

        printf("\nChoice:\t\t");
        char c[1+1];
        user_input(1, c);
        clr();

        if (c[0] == '0') //exit
            exit = 1;

        else if (c[0] == '1') //new graph
            main_new_graph(&list);

        else if (c[0] == '2') //read file
            main_read(&list);

        else if (c[0] == '3' && list != NULL) //delete graph
            main_del_graph(&list, &active);

        else if (c[0] == '4' && list != NULL) //pick graph
            main_pick_graph(list, &active);

        //Options relating to the active graph:
        else if (active != NULL)
        {
            if (c[0] == '5') //save
            {
                save(active->graph);
                clr();
            }

            else if (c[0] == '6') //draw
            {
                draw(active->graph, path);
                clr();
            }

            else if (c[0] == '7') //pathfinding
                main_pathfinding(active, &path);

            else if (c[0] == '8') //edit
            {
                path = free_path(path);
                while (!exit)
                    exit = edit_menu(active);
                exit = 0;
                clr();
            }

            else //invalid choice
                printf("Invalid input\n\n");
        }

        else //invalid choice
            printf("Invalid input\n\n");
    }


    //free path
    path = free_path(path);

    //free graphs
    while (list != NULL)
    {
        graphs_linked* temp = list->next;
        del_graph(list->graph);
        free(list);
        list = temp;
    }

    return 0;
}
