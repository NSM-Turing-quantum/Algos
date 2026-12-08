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

TreeNode *mirrorTree(TreeNode *root)
{
    TreeNode *temp;

    if (root == NULL)
        return NULL;

    temp = root->left;
    root->left = root->right;
    root->right = temp;

    mirrorTree(root->left);
    mirrorTree(root->right);

    return root;
}

void printInOrder(TreeNode *root)
{
    if (root == NULL)
        return;

    printInOrder(root->left);
    printf("%d ", root->val);
    printInOrder(root->right);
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
    printf("\n       4\n");
    printf("     /   \\\n");
    printf("    2     7\n");
    printf("   / \\   / \\\n");
    printf("  1   3 6   9\n\n");

    int arr1[] = {4, 2, 7, 1, 3, 6, 9};
    TreeNode *root1 = buildTree(arr1, 7);

    printf("In-order: ");
    printInOrder(root1);
    printf("\n");

    mirrorTree(root1);

    printf("Mirrored In-order: ");
    printInOrder(root1);
    printf("\n\n");

    freeTree(root1);

    return 0;
}
