#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

Node *createNode(int value)
{
    Node *node = malloc(sizeof(Node));

    if (node == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    node->data = value;
    node->left = NULL;
    node->right = NULL;

    return node;
}

long long treeSum(Node *root)
{
    if (root == NULL)
        return 0;

    long long leftSum = 0;
    long long rightSum = 0;

    #pragma omp task shared(leftSum) if(root->left != NULL)
    leftSum = treeSum(root->left);

    #pragma omp task shared(rightSum) if(root->right != NULL)
    rightSum = treeSum(root->right);

    #pragma omp taskwait

    return root->data + leftSum + rightSum;
}

int main(void)
{
    
    Node *root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);
    root->right->right = createNode(6);

    long long sum;

    #pragma omp parallel
    {
        #pragma omp single
        {
            sum = treeSum(root);
        }
    }

    printf("Sum of all nodes = %lld\n", sum);

    return 0;
}