#include <stdio.h>
#include <stdlib.h>

// 定义二叉树节点结构体
typedef struct TreeNode{
    char element;                 // 节点存储的数据
    struct TreeNode * left;       // 指向左子树的指针
    struct TreeNode * right;      // 指向右子树的指针
    int flag;                     // 用于后序遍历的时候判断是否左右都已完成遍历
} TreeNode;

// 定义栈节点结构体，用于非递归遍历
typedef struct StackNode{
    TreeNode * element;           // 栈中存储的二叉树节点指针
    struct StackNode * next;      // 指向下一个栈节点的指针
}StackNode;

typedef struct QueueNode{
    TreeNode * element;
    struct QueueNode * next;
} QueueNode;

typedef struct Queue{
    QueueNode * front;
    QueueNode * rear;
} Queue;

_Bool initQueue(Queue * head) {
    QueueNode * node = malloc(sizeof(struct QueueNode));
    if (node == NULL) return 0;
    head->front = head->rear = node;
    return 1;
}

_Bool offerQueue(Queue * head, TreeNode * element) {
    QueueNode * node = malloc(sizeof(struct QueueNode));
    if (node == NULL) return 0;
    node->element = element;
    head->rear->next = node;
    head->rear = node;
    return 1;
}

_Bool isQueueEmpty(Queue * head) {
    return head->rear == head->front;
}

TreeNode * pollQueue(Queue * head) {
    QueueNode * node = head->front->next;
    TreeNode * element = node->element;
    head->front->next = node->next;
    if (head->rear == node) head->rear = head->front;
    free(node);
    return element;
}

// 初始化栈
// 参数: head - 栈的头节点指针
void initStack(StackNode * head) {
    head->next = NULL;
}

// 将元素压入栈
// 参数: head - 栈的头节点指针
//      element - 要压入栈的二叉树节点指针
// 返回值: 成功返回1，失败返回0
_Bool pushStack(StackNode  * head, TreeNode * element) {
    StackNode * node = malloc(sizeof(struct StackNode));
    if (node == NULL) return 0;
    node->element = element;
    node->next = head->next;
    head->next = node;
    return 1;
}

// 判断栈是否为空
// 参数: head - 栈的头节点指针
// 返回值: 空返回1，非空返回0
_Bool isStackEmpty(StackNode * head) {
    return head->next == NULL;
}

// 弹出栈顶元素
// 参数: head - 栈的头节点指针
// 返回值: 栈顶的二叉树节点指针
TreeNode * popStack(StackNode * head) {
    StackNode * top = head->next;
    TreeNode * element = top->element;
    head->next = head->next->next;
    free(top);
    return element;
}

 TreeNode * peekStack(StackNode * head){   //这里新增一个peek操作，用于获取栈顶元素的值，但是不出栈，仅仅是值获取
     return head->next->element;
}

// 前序遍历二叉树（递归实现）
// 参数: root - 二叉树的根节点指针
void preOrderRecursion(TreeNode * root) {
    if(root == NULL) return;
    printf("%c",root->element);
    preOrderRecursion(root->left);
    preOrderRecursion(root->right);
}

// 前序遍历二叉树（非递归实现）
// 使用栈来模拟递归过程，避免递归调用的开销
// 参数: root - 二叉树的根节点指针
void preOrder(TreeNode * root) {
    StackNode head;                     // 创建栈头节点
    initStack(&head);                   // 初始化栈
    
    // 当根节点不为空或栈不为空时继续遍历
    while(root || !isStackEmpty(&head)) {
        // 沿左子树路径下沉，访问节点并入栈
        while(root) {
            printf("%c",root->element);  // 访问当前节点
            pushStack(&head,root);       // 将当前节点入栈
            root = root->left;           // 移动到左子节点
        }
        
        // 左子树遍历完毕，出栈并转向右子树
        TreeNode * node = popStack(&head);  // 弹出栈顶节点
        root = node->right;                 // 转向右子树
    }
}

// 中序遍历二叉树（递归实现）
// 参数: root - 二叉树的根节点指针
void inOrderRecursion(TreeNode * root) {
    if (root == NULL) return;
    inOrderRecursion(root->left);
    printf("%c",root->element);
    inOrderRecursion(root->right);
}

// 中序遍历二叉树（非递归实现）
// 使用栈来模拟递归过程，按照左-根-右的顺序遍历二叉树
// 参数: root - 二叉树的根节点指针
void inOrder(TreeNode * root) {
    StackNode head;                         // 创建栈头节点
    initStack(&head);                       // 初始化栈
    
    // 当根节点不为空或栈不为空时继续遍历
    while(root || !isStackEmpty(&head)) {
        // 沿左子树路径下沉，将节点入栈
        while(root) {
            pushStack(&head,root);
            root = root->left;
        }
        
        // 左子树遍历完毕，出栈并访问节点，然后转向右子树
        TreeNode * node = popStack(&head);   // 弹出栈顶节点
        printf("%c",node->element);         // 访问当前节点
        root = node->right;                  // 转向右子树
    }
}

// 后序遍历二叉树（递归实现）
// 按照左-右-根的顺序遍历二叉树
// 参数: root - 二叉树的根节点指针
void postOrderRecursion(TreeNode * root) {
    if (root ==NULL) return;
    postOrderRecursion(root->left);
    postOrderRecursion(root->right);
    printf("%c",root->element);
}

// 后序遍历二叉树（非递归实现）
// 使用栈和标志位来模拟递归过程，按照左-右-根的顺序遍历二叉树
// 参数: root - 二叉树的根节点指针
void postOrder(TreeNode * root) {
    StackNode head;                              // 创建栈头节点
    initStack(&head);                            // 初始化栈
    
    // 当根节点不为空或栈不为空时继续遍历
    while(root || !isStackEmpty(&head)) {
        // 沿左子树路径下沉，将节点入栈
        while(root) {
            pushStack(&head,root);
            root->flag = 0;                       // 设置标志位表示左子树已访问
            root = root->left;
        }
        
        // 获取栈顶节点但不出栈
        root = peekStack(&head);
        
        // 根据标志位判断右子树是否已访问
        if(root->flag == 0) {
            root->flag = 1;                       // 更新标志位表示右子树已访问
            root = root->right;                   // 转向右子树
        }else {
            printf("%c",root->element);          // 访问当前节点
            popStack(&head);                      // 弹出栈顶节点
            root = NULL;                          // 重置root指针
        }
    }
}

// 层序遍历二叉树（广度优先遍历）
// 使用队列实现二叉树的层序遍历，按照从上到下、从左到右的顺序访问节点
// 参数: root - 二叉树的根节点指针
void levelOrder(TreeNode * root) {
    Queue head;
    initQueue(&head);
    offerQueue(&head,root);
    while(!isQueueEmpty(&head)) {
        TreeNode * node = pollQueue(&head);
        printf("%c",node->element);
        if(node->left) {
            offerQueue(&head,node->left);
        }
        if(node->right) {
            offerQueue(&head,node->right);
        }
    }
}

 
int main(void){
    TreeNode * a = malloc(sizeof(TreeNode));
    TreeNode * b = malloc(sizeof(TreeNode));
    TreeNode * c = malloc(sizeof(TreeNode));
    TreeNode * d = malloc(sizeof(TreeNode));
    TreeNode * e = malloc(sizeof(TreeNode));
    TreeNode * f = malloc(sizeof(TreeNode));

    // 初始化所有节点
    a->element = 'A'; a->left = NULL; a->right = NULL;
    b->element = 'B'; b->left = NULL; b->right = NULL;
    c->element = 'C'; c->left = NULL; c->right = NULL;
    d->element = 'D'; d->left = NULL; d->right = NULL;
    e->element = 'E'; e->left = NULL; e->right = NULL;
    f->element = 'F'; f->left = NULL; f->right = NULL;

    // 建立关系
    a->left = b;
    a->right = c;
    b->left = d;
    b->right = e;
    c->right = f;
    levelOrder(a);

    return 0;
}