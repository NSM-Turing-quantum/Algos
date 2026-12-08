#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define EMPTY INT_MIN

typedef struct TreeNode
{
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

TreeNode *createNode(int val)
{
    TreeNode *newNode = (TreeNode *)malloc(sizeof(TreeNode));

    newNode->val = val;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

TreeNode *buildTree(int *arr, int size)
{
    if (size == 0 || arr[0] == EMPTY)
    {
        return NULL;
    }

    TreeNode **nodes = (TreeNode **)malloc(size * sizeof(TreeNode *));

    int i;

    for (i = 0; i < size; i++)
    {
        if (arr[i] != EMPTY)
        {
            nodes[i] = createNode(arr[i]);
        }
        else
        {
            nodes[i] = NULL;
        }
    }

    int leftI, rightI;

    for (i = 0; i < size; i++)
    {
        if (nodes[i] != NULL)
        {
            leftI = 2 * i + 1;
            rightI = 2 * i + 2;

            if (leftI < size)
            {
                nodes[i]->left = nodes[leftI];
            }
            if (rightI < size)
            {
                nodes[i]->right = nodes[rightI];
            }
        }
    }

    TreeNode *root = nodes[0];
    free(nodes);

    return root;
}

int CompleteTree(TreeNode *root)
{
    if (root == NULL)
        return 1;

    TreeNode **queue = (TreeNode **)malloc(sizeof(TreeNode *) * 100);

    int front = 0, rear = 0;
    int flag = 0;
    TreeNode *curr;

    queue[rear++] = root;

    while (front < rear)
    {
        curr = queue[front++];

        if (curr == NULL)
        {
            flag = 1;
        }
        else
        {
            if (flag == 1)
            {
                free(queue);
                return 0;
            }

            queue[rear++] = curr->left;
            queue[rear++] = curr->right;
        }
    }

    free(queue);
    return 1;
}

void freeTree(TreeNode *root)
{
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main()
{
    printf("       1\n");
    printf("      / \\\n");
    printf("     2   3\n");
    printf("    / \\  /\n");
    printf("   4  5 6\n\n");

    int arr1[] = {1, 2, 3, 4, 5, 6};
    TreeNode *root1 = buildTree(arr1, 6);

    if (CompleteTree(root1))
        printf("Result: Tree is complete.\n\n");
    else
        printf("Result: Tree is not complete.\n\n");

    freeTree(root1);


    printf("       1\n");
    printf("      / \\\n");
    printf("     2   3\n");
    printf("      \\\n");
    printf("       5\n\n");

    int arr2[] = {1, 2, 3, EMPTY, 5};
    TreeNode *root2 = buildTree(arr2, 5);

    if (CompleteTree(root2))
        printf("Result: Tree is complete.\n\n");
    else
        printf("Result: Tree is not complete.\n\n");

    freeTree(root2);

    return 0;
}
