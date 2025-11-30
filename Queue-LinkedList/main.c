#include <stdio.h>
#include <stdlib.h>

// 定义链表节点结构体
typedef struct Node {
    int element;              // 节点存储的元素值
    struct Node * next;       // 指向下一个节点的指针
} Node;

typedef struct Queue {
    Node * front;
    Node * rear;
} Queue;

/**
 * 初始化队列
 * @param queue 指向要初始化的队列结构体的指针
 * @return 成功返回1，失败返回0
 */
int init(Queue * queue) {
    // 创建队列头节点
    Node * head = malloc(sizeof(struct Node));
    if(head == NULL) {
        return 0;
    }
    head->next = NULL;
    // 设置队列的前后指针都指向头节点
    queue->front = queue->rear =  head;
    return 1;
}


/**
 * 向队列尾部添加元素
 * @param queue 队列指针
 * @param element 要添加的元素值
 * @return 添加成功返回1，内存分配失败返回0
 */
int offerQueue(Queue * queue, int element) {
    // 创建新节点
    Node * node = malloc(sizeof(struct Node));
    if (node == NULL) {
        return 0;
    }
    node->element = element;
    node->next = NULL;

    // 将新节点添加到队列尾部
    queue->rear->next = node;
    queue->rear = node;
    return 1;
}


/**
 * 从队列中取出并删除队首元素
 * @param queue 指向队列结构体的指针
 * @return 返回被删除的队首元素值
 */
int pollQueue(Queue * queue) {
    // 获取队首节点的下一个节点
    Node * tmp = queue->front->next;
    int e = tmp->element;

    // 将队首节点直接指向要删除节点的下一个节点，实现节点删除
    queue->front->next = tmp->next;

    // 如果删除的是队尾节点，则需要更新队尾指针
    if (queue->rear == tmp) {
        queue->rear = queue->front;
    }

    // 释放被删除节点的内存
    free(tmp);
    return e;
}


/**
 * 判断队列是否为空
 * @param queue 指向队列结构体的指针
 * @return 队列为空时返回true，否则返回false
 */
_Bool isEmpty(Queue * queue) {
  // 当队列的头指针等于尾指针时，表示队列为空
  return  queue->front == queue->rear;
}


/**
 * 打印队列中的所有元素
 * @param queue 指向要打印的队列的指针
 * @return 无返回值
 *
 * 该函数遍历队列中的每个节点，打印节点存储的元素值，
 * 元素之间用空格分隔，最后换行结束输出。
 */
void printQueue(Queue * queue) {
    /* 从队列的第一个有效节点开始遍历 */
    Node * node = queue->front->next;
    while(1) {
        /* 打印当前节点的元素值 */
        printf("%d ", node->element);
        /* 判断是否到达队列尾部，如果是则结束循环 */
        if (node == queue->rear) {
            break;
        } else {
            /* 移动到下一个节点 */
            node = node->next;
        }
    }
    /* 输出换行符结束本次打印 */
    printf("\n");
}

// 主函数
int main(void) {
    Queue queue;
    init(&queue);
    for (int i = 0; i < 5; ++i) {
        offerQueue(&queue, i*100);
    }
    printQueue(&queue);
    while(!isEmpty(&queue)) {
        printf("%d ", pollQueue(&queue));
    }
    return 0;
}