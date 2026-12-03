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

int SameTree(TreeNode *a, TreeNode *b)
{
    if (a == NULL && b == NULL)
        return 1;

    if (a == NULL || b == NULL)
        return 0;

    return (a->val == b->val) && SameTree(a->left, b->left) && SameTree(a->right, b->right);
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
    printf("       1                1\n");
    printf("      / \\              / \\\n");
    printf("     2   3            2   3\n");
    printf("    / \\              / \\\n");
    printf("   4   5            4   5\n\n");

    int arr1[] = {1, 2, 3, 4, 5};
    int arr2[] = {1, 2, 3, 4, 5};

    TreeNode *root1 = buildTree(arr1, 5);
    TreeNode *root2 = buildTree(arr2, 5);

    if (SameTree(root1, root2))
        printf("Result: Trees are identical.\n");
    else
        printf("Result: Trees are not identical.\n");

    freeTree(root1);
    freeTree(root2);

    printf("       1                1\n");
    printf("      / \\              / \\\n");
    printf("     2   3            2   3\n");
    printf("    /                      \\\n");
    printf("   4                        4\n\n");

    int arr3[] = {1, 2, 3, 4, EMPTY};
    int arr4[] = {1, 2, 3, EMPTY, 4};

    TreeNode *root3 = buildTree(arr3, 5);
    TreeNode *root4 = buildTree(arr4, 5);

    if (SameTree(root3, root4))
        printf("Result: Trees are identical.\n");
    else
        printf("Result: Trees are not identical.\n");

    freeTree(root3);
    freeTree(root4);

    printf("       1                1\n");
    printf("      / \\              / \\\n");
    printf("     2   3            3   4\n\n");

    int arr5[] = {1, 2, 3};
    int arr6[] = {1, 3, 4};

    TreeNode *root5 = buildTree(arr5, 3);
    TreeNode *root6 = buildTree(arr6, 3);

    if (SameTree(root5, root6))
        printf("Result: Trees are identical.\n\n");
    else
        printf("Result: Trees are not identical.\n\n");

    freeTree(root5);
    freeTree(root6);

    return 0;
}
