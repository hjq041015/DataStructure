#include <stdio.h>
#include <stdlib.h>

// Huffman树节点结构体
typedef struct TreeNode {
    char element;                // 存储字符
    struct TreeNode * left;      // 左子节点指针
    struct TreeNode * right;     // 右子节点指针
    int value;                   // 节点权重(频率)
} TreeNode;

// 队列节点结构体(用于优先队列实现)
typedef struct QueueNode {
    TreeNode * element;          // 指向树节点的指针
    struct QueueNode * next;     // 指向下一个队列节点
} QueueNode;

// 队列结构体
typedef struct Queue {
    QueueNode * front;           // 队列头指针
    QueueNode * rear;            // 队列尾指针
} Queue;

// 初始化队列
_Bool initQueue(Queue * head) {
    QueueNode * node = malloc(sizeof(struct QueueNode));  // 分配内存
    if (node == NULL) return 0;  // 内存分配失败返回false
    head->front = head->rear = node;  // 初始化头尾指针指向哨兵节点
    node->next = NULL;           // 哨兵节点next置空
    return 1;                    // 成功返回true
}

// 向队列中添加元素(按权重排序实现优先队列)
_Bool offerQueue(Queue * head, TreeNode * element) {
    QueueNode * node = malloc(sizeof(struct QueueNode));  // 创建新节点
    if(node == NULL) return 0;   // 内存分配失败返回false
    node->element = element;     // 设置节点元素
    node->next = NULL;           // 初始化next指针

    // 找到合适的插入位置(按权重从小到大排序)
    QueueNode * pre = head->front;
    while(pre->next && pre->next->element->value <= element->value) {
        pre = pre->next;
    }

    // 插入新节点
    node->next = pre->next;
    pre->next = node;

    // 如果插入到最后，更新尾指针
    if (node->next == NULL) {
        head->rear = node;
    }
    return 1;                    // 成功返回true
}

// 从队列头部取出元素
TreeNode * pollQueue(Queue * head) {
    // 队列为空则返回NULL
    if (head->rear == head->front) return NULL;

    QueueNode * node = head->front->next;  // 获取第一个有效节点
    TreeNode * element = node->element;    // 获取树节点
    head->front->next = node->next;        // 更新头节点的next指针

    // 如果取出的是最后一个节点，更新尾指针
    if (head->rear == node) {
        head->rear = head->front;
    }

    free(node);                  // 释放队列节点内存
    return element;              // 返回树节点
}

// 创建新的树节点
TreeNode * createNode(char element, int value) {
    TreeNode * node = malloc(sizeof(struct TreeNode));  // 分配节点内存
    if (node == NULL) return 0;  // 内存分配失败返回NULL
    node->element = element;     // 设置字符值
    node->value = value;         // 设置权重值
    node->left = node->right = NULL;  // 初始化左右子节点为空
    return node;                 // 返回创建的节点
}

// 递归生成字符的Huffman编码
int encodeBuf(TreeNode *root, char target, char *buffer, int depth) {
    if (root == NULL) return 0;  // 空节点返回0

    // 是叶子节点并且字符相同
    if (root->left == NULL && root->right == NULL && root->element == target) {
        buffer[depth] = '\0';    // 字符串结束符
        return 1;                // 找到目标字符返回1
    }

    // 尝试左边(左子树编码为'0')
    buffer[depth] = '0';
    if (encodeBuf(root->left, target, buffer, depth + 1)) {
        return 1;                // 找到则返回1
    }

    // 尝试右边(右子树编码为'1')
    buffer[depth] = '1';
    if (encodeBuf(root->right, target, buffer, depth + 1)) {
        return 1;                // 找到则返回1
    }

    return 0;                    // 未找到返回0
}

// 打印字符的Huffman编码
void printEncode(TreeNode *root, char e) {
    char code[256];              // 编码缓冲区
    if (encodeBuf(root, e, code, 0)) {  // 生成编码成功
        printf("%c 的编码为：%s\n", e, code);  // 打印编码结果
    } else {
        printf("未找到字符 %c\n", e);  // 未找到字符
    }
}

// 主函数
int main(void){
    Queue head;                  // 创建队列
    initQueue(&head);            // 初始化队列

    // 添加字符及其频率到队列中
    offerQueue(&head, createNode('A', 5));
    offerQueue(&head, createNode('B', 16));
    offerQueue(&head, createNode('C', 8));
    offerQueue(&head, createNode('D', 13));

    // 构建Huffman树
    while(head.front->next != head.rear) {  // 队列中还有多个元素
        TreeNode * left = pollQueue(&head);   // 取出权重最小的节点作为左子树
        TreeNode * right = pollQueue(&head);  // 取出权重次小的节点作为右子树
        TreeNode * node = createNode(' ',left->value + right->value);  // 创建新节点
        node->right = right;       // 设置右子树
        node->left = left;         // 设置左子树
        offerQueue(&head,node);    // 将新节点加入队列
    }

    TreeNode * root = pollQueue(&head);  // 取出最终的根节点

    // 输出各字符的Huffman编码
    printEncode(root, 'A');
    printEncode(root, 'B');
    printEncode(root, 'C');
    printEncode(root, 'D');

    return 0;
}
