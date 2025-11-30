#include <stdio.h>
#include <stdlib.h>

// 定义二叉搜索树的节点结构体
typedef struct TreeNode{
    int element;                 // 节点存储的元素值
    struct TreeNode * left;      // 指向左子树的指针
    struct TreeNode * right;     // 指向右子树的指针
} TreeNode;

// 创建新节点函数
// 参数：element - 要存储的整数值
// 返回值：新创建的节点的指针，失败返回NULL
TreeNode * create(int element) {
    TreeNode * node = malloc(sizeof(struct TreeNode));  // 分配内存
    if(node == NULL) return NULL;                       // 内存分配失败处理
    node->element = element;                            // 设置节点值
    node->left = node->right = NULL;                    // 初始化左右子树为空
    return node;
}

// 向二叉搜索树中插入元素
// 参数：root - 树的根节点指针，element - 要插入的元素值
// 返回值：插入后的树的根节点指针
TreeNode * insert(TreeNode * root, int element) {
    if(root) {                                          // 如果当前节点不为空
        if(element < root->element) {                  // 插入值小于当前节点值，向左子树插入
            root->left = insert(root->left,element);
        }else if (element > root->element) {           // 插入值大于当前节点值，向右子树插入
            root->right = insert(root->right,element);
        }
        // 如果值相等，不做处理（二叉搜索树通常不包含重复值）
    }else {                                             // 当前节点为空，创建新节点
        root = create(element);
    }
    return root;
}

// 中序遍历二叉搜索树（从小到大输出）
// 参数：root - 树的根节点指针
void inOrder(TreeNode * root) {
    if(root == NULL) return;                            // 空节点直接返回
    inOrder(root->left);                                // 先遍历左子树
    printf("%d ",root->element);                        // 输出当前节点值
    inOrder(root->right);                               // 再遍历右子树
}

// 在二叉搜索树中查找目标值
// 参数：root - 树的根节点指针，target - 要查找的目标值
// 返回值：找到的节点指针，未找到返回NULL
TreeNode * find(TreeNode * root, int target) {
    while(root) {                                       // 当节点不为空时继续查找
        if(root->element > target) {                   // 目标值小于当前节点值，向左查找
            root = root->left;
        }else if(root->element < target) {            // 目标值大于当前节点值，向右查找
            root = root->right;
        }else {                                        // 找到目标值
            return root;
        }
    }
    return NULL;                                       // 未找到，返回NULL
}

// 查找子树中的最大值节点（最右边的节点）
// 参数：root - 子树的根节点指针
// 返回值：最大值节点的指针
TreeNode * findMax(TreeNode * root) {
    while(root && root->right) {                       // 沿着右子树一直向下查找
        root = root->right;
    }
    return root;
}

// 从二叉搜索树中删除指定元素
// 参数：root - 树的根节点指针，target - 要删除的目标值
// 返回值：删除后的树的根节点指针
TreeNode * delete(TreeNode * root, int target) {
    if(root == NULL) return NULL;                       // 空树直接返回

    if(root->element > target) {                       // 目标值小于当前节点值，在左子树中删除
        root->left = delete(root->left,target);
    }else if(root->element < target) {                // 目标值大于当前节点值，在右子树中删除
        root->right = delete(root->right,target);
    }else {                                            // 找到要删除的节点
        if(root->right && root->left) {                // 节点有两个子树
            TreeNode * max = findMax(root->left);       // 找到左子树中的最大值
            root->element = max->element;              // 用最大值替换当前节点值
            root->left = delete(root->left,root->element); // 删除左子树中的最大值节点
        }else {                                        // 节点只有一个子树或无子树
            TreeNode * tmp = root;                     // 保存当前节点指针以便释放内存
            if(root->right) {                          // 只有右子树
                root = root->right;
            }else if(root->left) {                     // 只有左子树
                root = root->left;
            }
            free(tmp);                                 // 释放原节点内存
        }
    }
    return root;
}


int main(void){
    TreeNode * root = insert(NULL,18);

    insert(root, 10);
    insert(root, 20);
    insert(root, 7);
    insert(root, 15);
    insert(root, 22);
    insert(root, 9);

    inOrder(root);
    printf("\n");


    printf("%p\n", find(root,20));
    printf("%p\n", find(root,88));

    return 0;
}
