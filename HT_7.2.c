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

int isTreeHelper(Graph *graph, int v, int parent, int *visited)
{
    AdjNode *temp;
    visited[v] = 1;
    temp = graph->adjLists[v];
    while (temp != NULL)
    {
        if (!visited[temp->val])
        {
            if (!isTreeHelper(graph, temp->val, v, visited))
            {
                return 0;
            }
        }
        else if (temp->val != parent)
        {
            return 0;
        }
        temp = temp->next;
    }
    return 1;
}

int isTree(Graph *graph)
{
    int i;
    int *visited;
    int result;
    if (graph->size == 0)
    {
        return 0;
    }
    visited = (int *)calloc(graph->size, sizeof(int));
    result = isTreeHelper(graph, 0, -1, visited);
    if (result)
    {
        for (i = 0; i < graph->size; i++)
        {
            if (!visited[i])
            {
                result = 0;
                break;
            }
        }
    }
    free(visited);
    return result;
}

int main()
{
    Graph *g1 = createGraph(4);
    Graph *g2 = createGraph(3);

    addEdge(g1, 0, 1);
    addEdge(g1, 1, 0);
    addEdge(g1, 0, 2);
    addEdge(g1, 2, 0);
    addEdge(g1, 1, 3);
    addEdge(g1, 3, 1);

    printGraph(g1);
    printf("Is tree: %d\n\n", isTree(g1));

    addEdge(g2, 0, 1);
    addEdge(g2, 1, 0);
    addEdge(g2, 1, 2);
    addEdge(g2, 2, 1);
    addEdge(g2, 2, 0);
    addEdge(g2, 0, 2);

    printGraph(g2);
    printf("Is tree: %d\n", isTree(g2));

    freeGraph(g1);
    freeGraph(g2);

    return 0;
}
