#include <stdio.h>
#include <stdlib.h>

typedef struct AdjNode
{
    int val;
    struct AdjNode *next;
} AdjNode;

typedef struct Graph
{
    int size;
    AdjNode **adjLists;
} Graph;

AdjNode *createAdjNode(int val)
{
    AdjNode *newNode = (AdjNode *)malloc(sizeof(AdjNode));
    newNode->val = val;
    newNode->next = NULL;

    return newNode;
}

Graph *createGraph(int size)
{
    int i;
    Graph *graph = (Graph *)malloc(sizeof(Graph));
    graph->size = size;
    graph->adjLists = (AdjNode **)malloc(size * sizeof(AdjNode *));
    for (i = 0; i < size; i++)
    {
        graph->adjLists[i] = NULL;
    }
    return graph;
}

void addEdge(Graph *graph, int src, int val)
{
    AdjNode *newNode = createAdjNode(val);
    newNode->next = graph->adjLists[src];
    graph->adjLists[src] = newNode;
}

void printGraph(Graph *graph)
{
    int i;
    AdjNode *temp;
    for (i = 0; i < graph->size; i++)
    {
        printf("Vertex %d:", i);
        temp = graph->adjLists[i];
        while (temp != NULL)
        {
            printf(" -> %d", temp->val);
            temp = temp->next;
        }
        printf("\n");
    }
}

int dfsCycle(Graph *graph, int v, int *visited)
{
    AdjNode *temp;
    if (visited[v] == 1)
    {
        return 1;
    }
    if (visited[v] == 2)
    {
        return 0;
    }
    visited[v] = 1;
    temp = graph->adjLists[v];
    while (temp != NULL)
    {
        if (dfsCycle(graph, temp->val, visited))
        {
            return 1;
        }
        temp = temp->next;
    }
    visited[v] = 2;
    return 0;
}

int Cycle(Graph *graph)
{
    int i;
    int *visited = (int *)calloc(graph->size, sizeof(int));
    for (i = 0; i < graph->size; i++)
    {
        if (visited[i] == 0)
        {
            if (dfsCycle(graph, i, visited))
            {
                free(visited);
                return 1;
            }
        }
    }
    free(visited);
    return 0;
}

void freeGraph(Graph *graph)
{
    int i;
    AdjNode *current;
    AdjNode *next;
    for (i = 0; i < graph->size; i++)
    {
        current = graph->adjLists[i];
        while (current != NULL)
        {
            next = current->next;
            free(current);
            current = next;
        }
    }
    free(graph->adjLists);
    free(graph);
}

int main()
{
    Graph *g1 = createGraph(3);
    Graph *g2 = createGraph(4);

    addEdge(g1, 0, 1);
    addEdge(g1, 1, 2);
    addEdge(g1, 2, 0);

    printGraph(g1);
    printf("Has cycle: %d\n\n", Cycle(g1));

    addEdge(g2, 0, 1);
    addEdge(g2, 0, 2);
    addEdge(g2, 1, 3);

    printGraph(g2);
    printf("Has cycle: %d\n", Cycle(g2));

    freeGraph(g1);
    freeGraph(g2);

    return 0;
}
