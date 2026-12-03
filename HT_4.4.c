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

int findMin(TreeNode *root)
{
    if (root == NULL)
        return 0;

    while (root->left != NULL)
        root = root->left;
    return root->val;
}

int findMax(TreeNode *root)
{
    if (root == NULL)
        return 0;

    while (root->right != NULL)
        root = root->right;

    return root->val;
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
    printf("\n             8\n           /   \\\n          4     10\n        /  \\   /  \\\n       2    6 9    11\n      / \\  / \\\n     1   3 5  7\n\n");

    int arr1[] = {8, 4, 10, 2, 6, 9, 11, 1, 3, 5, 7, EMPTY, EMPTY};

    TreeNode *root1 = buildTree(arr1, 13);

    printf("Minimum value: %d\n", findMin(root1));
    printf("Maximum value: %d\n", findMax(root1));
    printf("Product: %d\n", findMin(root1) * findMax(root1));
    freeTree(root1);


    printf("\n       1\n        \\\n         2\n           \\\n            3\n\n");

    int arr2[] = {1, EMPTY, 2, EMPTY, EMPTY, EMPTY, 3};

    TreeNode *root2 = buildTree(arr2, 7);

    printf("Minimum value: %d\n", findMin(root2));
    printf("Maximum value: %d\n", findMax(root2));
    printf("Product: %d\n", findMin(root2) * findMax(root2));
    freeTree(root2);

    return 0;
}
