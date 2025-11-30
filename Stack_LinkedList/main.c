#include <stdio.h>
#include <stdlib.h>

// 链表实现栈

// 定义栈的链表节点结构体
// element: 存储数据元素
// next: 指向下一个节点的指针
typedef struct Stack {
    int element;
    struct Stack * next;
} Stack;

// 初始化栈函数
// 参数: head - 指向栈顶节点的指针
// 功能: 将栈顶节点的next指针置为NULL，表示创建一个空栈
void init(Stack * head) {
    head->next = NULL;
}

// 入栈操作函数
// 参数: head - 指向栈顶节点的指针
//      element - 要入栈的数据元素
// 返回值: 操作成功返回1，内存分配失败返回0
// 功能: 在栈顶插入一个新元素
int push(Stack * head, int element) {
    // 为新节点分配内存空间
    Stack * node = malloc(sizeof(struct Stack));
    if (node == NULL) {
        // 内存分配失败，返回0表示操作失败
        return 0;
    }
    // 设置新节点的数据和指针
    node->element = element;
    node->next = head->next;  // 新节点指向原来的第一个节点
    head->next = node;        // 栈顶指针指向新节点
    return 1;                 // 操作成功，返回1
}

// 判断栈是否为空函数
// 参数: head - 指向栈顶节点的指针
// 返回值: 栈为空返回true(1)，栈不为空返回false(0)
_Bool isEmpty(Stack * head) {
    return head->next == NULL;
}

// 出栈操作函数
// 参数: head - 指向栈顶节点的指针
// 返回值: 操作成功返回出栈元素值，栈为空时返回-1
// 功能: 删除栈顶元素并返回其值
int pop(Stack * head) {
    // 检查栈是否为空
    if(isEmpty(head)) {
        return -1;  // 栈为空，无法出栈，返回-1
    }
    // 保存栈顶节点指针
    Stack * tmp = head->next;
    // 保存栈顶元素值
    int e = tmp->element;
    // 栈顶指针指向第二个节点
    head->next = tmp->next;
    // 释放原栈顶节点内存
    free(tmp);
    // 返回出栈元素值
    return e;
}

// 打印栈中所有元素函数
// 参数: head - 指向栈顶节点的指针
// 功能: 从栈顶到栈底依次打印所有元素
void printStack(Stack * head) {
    head = head->next;  // 从第一个实际数据节点开始遍历
    while(head) {       // 遍历所有节点
        printf("%d ",head->element);  // 打印当前节点元素值
        head = head->next;            // 移动到下一个节点
    }
    printf("| \n");     // 打印结束标识符
}

// 主函数
// 功能: 演示链表栈的基本操作
int main(void) {
    // 创建栈的头节点(哨兵节点)
    Stack  head;
    // 初始化栈
    init(&head);
    // 循环入栈: 将10, 20, 30, 40, 50依次入栈
    for(int i = 1; i < 6; i++) {
        push(&head, i*10);
    }
    // 打印当前栈中所有元素
    printStack(&head);
    // 循环出栈: 当栈不为空时，依次出栈并打印元素值
    while(!isEmpty(&head)) {
        printf("%d ", pop(&head));
    }
    // 打印换行符，使输出更美观
    printf("\n");

    return 0;
}