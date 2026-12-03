#include <stdio.h>
#include <stdlib.h>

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

int minDepth(TreeNode *root)
{
    if (root == NULL)
        return 0;

    TreeNode **queue = (TreeNode **)malloc(sizeof(TreeNode *) * 100);

    int front = 0, rear = 0, depth = 1;
    int i, level;

    queue[rear++] = root;
    TreeNode *curr;

    while (front < rear)
    {
        level = rear - front;
        for (i = 0; i < level; i++)
        {
            curr = queue[front++];

            if (curr->left == NULL && curr->right == NULL)
            {
                free(queue);
                return depth;
            }

            if (curr->left != NULL)
                queue[rear++] = curr->left;
            if (curr->right != NULL)
                queue[rear++] = curr->right;
        }
        depth++;
    }

    free(queue);
    return depth;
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
    printf("\n       1\n      / \\\n     2   3\n    / \\\n   4   5\n\n");

    TreeNode *root1 = createNode(1);
    root1->left = createNode(2);
    root1->right = createNode(3);
    root1->left->left = createNode(4);
    root1->left->right = createNode(5);

    printf("Minimal depth: %d\n", minDepth(root1));
    freeTree(root1);
    printf("\n");

    printf("\n       1\n      / \n     2\n    / \n   3\n    \\\n     4\n\n");

    TreeNode *root2 = createNode(1);
    root2->left = createNode(2);
    root2->left->left = createNode(3);
    root2->left->left->right = createNode(4);

    printf("Minimal depth: %d\n", minDepth(root2));
    freeTree(root2);

    return 0;
}
