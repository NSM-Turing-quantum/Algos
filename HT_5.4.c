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

void kHelper(TreeNode *root, int k, int *count, int *result)
{
    if (root == NULL || *count >= k)
        return;

    kHelper(root->left, k, count, result);

    if (*count < k)
    {
        (*count)++;
        if (*count == k)
        {
            *result = root->val;
            return;
        }
    }

    kHelper(root->right, k, count, result);
}

int kSmallest(TreeNode *root, int k)
{
    int count = 0;
    int result = -1;

    if (k <= 0)
        return -1;

    kHelper(root, k, &count, &result);

    return result;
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
    printf("       5\n");
    printf("      / \\\n");
    printf("     2   8\n");
    printf("    / \\  /\n");
    printf("   1  4 7\n\n");

    int arr1[] = {5, 2, 8, 1, 4, 7};
    TreeNode *root1 = buildTree(arr1, 6);

    printf("K=1 Smallest: %d\n", kSmallest(root1, 1));
    printf("K=3 Smallest: %d\n", kSmallest(root1, 3));

    freeTree(root1);

    return 0;
}
