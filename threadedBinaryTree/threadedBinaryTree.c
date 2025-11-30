#include <stdio.h>
#include <stdlib.h>

/**
 * 线索二叉树节点结构体
 * element: 节点存储的数据
 * left: 左孩子指针或前驱线索
 * right: 右孩子指针或后继线索
 * leftFlag: 左标志位，0表示指向左孩子，1表示指向前驱
 * rightFlag: 右标志位，0表示指向右孩子，1表示指向后继
 */
typedef struct TreeNode{
    char element;
    struct TreeNode * left;
    struct TreeNode * right;
    int leftFlag;
    int rightFlag;
} TreeNode;

/**
 * 创建一个新的树节点
 * @param element 节点数据
 * @return 新创建的节点指针，失败返回NULL
 */
TreeNode * createNode(char element) {
    TreeNode * node = malloc(sizeof(struct TreeNode));
    if (node == NULL) return NULL;
    node->left = node->right = NULL;
    node->rightFlag = node->leftFlag = 0;
    node->element = element;
    return node;
}

// 全局变量，用于记录线索化过程中的前一个节点
TreeNode * pre = NULL;

/**
 * 先序线索化二叉树
 * @param root 树的根节点
 */
void preOrderThreaded(TreeNode * root) {
    if (root == NULL) return;
    // 如果当前节点的左子树为空，则将左指针指向前驱节点
    if (root->left == NULL) {
        root->left = pre;
        root->leftFlag = 1;
    }
    // 如果前一个节点的右子树为空，则将前一个节点的右指针指向当前节点
    if (pre && pre->right == NULL) {
        pre->right = root;
        pre->rightFlag = 1;
    }

    pre = root;

    // 递归线索化左子树（只有当左子树不是线索时）
    if (root->leftFlag == 0) {
        preOrderThreaded(root->left);
    }
    // 递归线索化右子树（只有当右子树不是线索时）
    if (root->rightFlag == 0) {
        preOrderThreaded(root->right);
    }

}

/**
 * 先序遍历线索二叉树
 * @param root 树的根节点
 */
void preOrder(TreeNode * root) {
    while(root) {
        printf("%c",root->element);
        // 如果左标志为0，说明左指针指向左孩子，继续向左
        if (root->leftFlag == 0) {
            root = root->left;
        }else {
            // 否则左指针是线索，直接指向后继节点
            root = root->right;
        }
    }
}

/**
 * 中序线索化二叉树
 * @param root 树的根节点
 */
void inOrderThreaded(TreeNode * root) {
    if(root == NULL) return;
    // 递归线索化左子树
    if(root->leftFlag == 0) {
        inOrderThreaded(root->left);
    }
    // 处理当前节点
    // 如果当前节点的左子树为空，则将左指针指向前驱节点
    if(root->left == NULL) {
        root->left = pre;
        root->leftFlag = 1;
    }
    // 如果前一个节点的右子树为空，则将前一个节点的右指针指向当前节点
    if(pre && pre->right == NULL) {
        pre->right = root;
        pre->rightFlag = 1;
    }

    pre = root;

    // 递归线索化右子树
    if(root->rightFlag == 0) {
        inOrderThreaded(root->right);
    }
}

/**
 * 中序遍历线索二叉树
 * @param root 树的根节点
 */
void inOrder(TreeNode * root) {
    while(root) {
        // 一直向左走到最左边的节点
        while(root && root->leftFlag == 0) {
            root = root->left;
        }
        printf("%c",root->element);
        // 如果右标志为1，说明右指针是线索，直接输出后继节点
        while(root && root->rightFlag == 1) {
            root = root->right;
            printf("%c",root->element);
        }
        // 移动到右子树
        root = root->right;
    }
}

/**
 * 后序线索化二叉树
 * @param root 树的根节点
 */
void postOrderThreaded(TreeNode * root) {
    if(root == NULL) return;
    // 递归线索化左子树
    if (root->leftFlag == 0) {
        postOrderThreaded(root->left);
    }
    // 递归线索化右子树
    if (root->rightFlag == 0) {
        postOrderThreaded(root->right);
    }
    // 处理当前节点
    // 如果当前节点的左子树为空，则将左指针指向前驱节点
    if(root->left == NULL) {
        root->left = pre;
        root->leftFlag = 1;
    }
    // 如果前一个节点的右子树为空，则将前一个节点的右指针指向当前节点
    if( pre && pre->right == NULL) {
        pre->right = root;
        pre->rightFlag = 1;
    }

    pre = root;
}

/**
 * 后序遍历普通二叉树（非线索化遍历）
 * @param root 树的根节点
 */
void postOrder(TreeNode * root) {
    if(root == NULL) return;
    postOrder(root->left);
    postOrder(root->right);
    printf("%c",root->element);
}

/**
 * 主函数，测试线索二叉树功能
 */
int main(void) {
    TreeNode * a = createNode('A');
    TreeNode * b = createNode('B');
    TreeNode * c = createNode('C');
    TreeNode * d = createNode('D');
    TreeNode * e = createNode('E');

    a->left = b;
    b->left = d;
    a->right = c;
    b->right = e;

    inOrderThreaded(a);
    inOrder(a);

    return 0;

}