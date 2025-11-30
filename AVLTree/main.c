#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode{
    int element;                 // 节点存储的元素值
    struct TreeNode * left;      // 指向左子树的指针
    struct TreeNode * right;     // 指向右子树的指针
    int height;
} TreeNode;


TreeNode * create(int element) {
    TreeNode * node = malloc(sizeof(struct TreeNode));
    if(node == NULL) return NULL;
    node->element = element;
    node->left = node->right = NULL;
    node->height = 1;
    return node;
}

int getHeight(TreeNode * root) {
    if(root == NULL) return 0;
    return root->height;
}

int max(int a, int b) {
    return a > b ? a : b;
}

TreeNode * leftRotation(TreeNode * root) {
    TreeNode * newRoot = root->right;
    root->right = newRoot->left;
    newRoot->left = root;

    root->height = max(getHeight(root->right), getHeight(root->left)) + 1;
    newRoot->height = max(getHeight(newRoot->right), getHeight(newRoot->left)) + 1;
    return newRoot;
}

TreeNode * rightRotation(TreeNode * root) {
    TreeNode  * newRoot = root->left;
    root->left = newRoot->right;
    newRoot->right = root;

    root->height = max(getHeight(root->right), getHeight(root->left)) + 1;
    newRoot->height = max(getHeight(newRoot->right), getHeight(newRoot->left)) + 1;
    return newRoot;
}

TreeNode * leftRightRotation(TreeNode * root) {
    TreeNode * node = leftRotation(root->left);
    return rightRotation(root);
}

TreeNode * rightLeftRotation(TreeNode * root) {
    TreeNode * node = rightRotation(root->right);
    return leftRotation(root);
}

TreeNode * insert(TreeNode * root, int target) {
    if(root == NULL) {
        root = create(target);
    } else if(root->element > target) {
        root->left = insert(root->left,target);
        if(getHeight(root->left) - getHeight(root->right) > 1) {
            if(root->left->element > target) {
                rightRotation(root);
            }else if(root->left->element < target) {
                leftRightRotation(root);
            }
        }
    } else if(root->element < target) {
        root->right = insert(root->right, target);
        if(getHeight(root->left) - getHeight(root->right) < -1) {
            if(root->right->element < target) {
                leftRotation(root);
            }else if(root->right->element > target) {
                rightLeftRotation(root);
            }
        }
    }
    root->height = max(getHeight(root->right), getHeight((root->left)));
    return root;
}


int main(void) {

    return 0;
}
