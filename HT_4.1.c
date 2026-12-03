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
    if (!newNode)
    {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }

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

void printTree(TreeNode *root)
{
    if (root == NULL)
        return;

    printTree(root->left);
    printf("%d ", root->val);
    printTree(root->right);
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
    printf("\n       1\n      / \\\n     2   3\n    / \\ / \\\n   4  5 6  7\n\n");
    int arr1[] = {1, 2, 3, 4, 5, 6, 7};
    int size = 7;

    TreeNode *root1 = buildTree(arr1, size);
    printf("Tree is: ");
    printTree(root1);
    printf("\n");
    freeTree(root1);


    printf("\n        10\n          \\\n          20\n         /  \\\n       30    40\n\n");
    int arr2[] = {10, EMPTY, 20, EMPTY, EMPTY, 30, 40};

    TreeNode *root2 = buildTree(arr2, size);
    printf("Tree is: ");
    printTree(root2);
    printf("\n");
    freeTree(root2);

    return 0;
}
