#include <stdio.h>
#include <stdlib.h>


#define MAX_CAPACITY 10

/**
 * 队列结构体定义
 * 用于实现循环队列的数据结构
 */
typedef struct Queue{
    int * array;    // 存储队列元素的数组指针
    int capacity;   // 队列容量（实际分配的空间大小）
    int front;      // 队首指针，指向队列第一个有效元素的前一个位置
    int rear;       // 队尾指针，指向队列最后一个有效元素的位置
} Queue;



/**
 * 初始化队列
 * @param queue 指向队列结构体的指针
 * @return 成功返回1，失败返回0
 */
int init(Queue * queue) {
    // 为队列分配内存空间，多分配一个元素的空间用于判断队列满状态
    queue->array = malloc(sizeof(int) * (MAX_CAPACITY + 1));
    if (queue->array == NULL) {
        return 0;
    }
    // 设置队列容量和初始状态
    queue->capacity = MAX_CAPACITY + 1;
    queue->front = queue->rear = 0;
    return 1;
}


/**
 * 判断队列是否已满
 * @param queue 指向队列结构体的指针
 * @return 队列满时返回true，否则返回false
 */
_Bool isFull(Queue * queue) {
    // 通过判断队尾指针加1后对容量取模是否等于队头指针来判断队列是否已满
    return (queue->rear + 1) % queue->capacity == queue->front;
}


/**
 * 判断队列是否为空
 * @param queue 指向队列结构体的指针
 * @return 队列为空时返回true，否则返回false
 */
_Bool isEmpty(Queue * queue) {
    return queue->front == queue->rear;
}


/**
 * 向队列中添加元素
 * @param queue 队列指针
 * @param element 要添加的元素
 * @return 添加成功返回1，队列满时返回0
 */
int offerQueue(Queue * queue, int element) {
    // 检查队列是否已满
    if(isFull(queue)) {
        return 0;
    }

    // 将元素添加到队列尾部
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->array[queue->rear] = element;
    return 1;
}


/**
 * 从队列中取出队首元素
 * @param queue 队列指针
 * @return 成功时返回队首元素值，队列为空时返回-1
 */
int pollQueue(Queue * queue) {
    // 检查队列是否为空
    if (isEmpty(queue)) {
        return -1;
    }

    // 移动队首指针到下一个位置（循环队列）
    queue->front = (queue->front + 1) % queue->capacity;

    // 返回队首元素
    return queue->array[queue->front];
}


/**
 * 打印队列中的所有元素
 * @param queue 指向要打印的队列的指针
 */
void printQueue(Queue * queue) {
    int i = queue->front;
    // 遍历队列中的所有元素并打印
    do {
        i = (i + 1) % queue->capacity;
        printf("%d ",queue->array[i]);
    } while (i != queue->rear);
    printf("\n");
}




// 主函数，测试队列操作
int main(void) {
    Queue queue;
    init(&queue);
    for (int i = 0; i < 5 ; ++i) {
        offerQueue(&queue, i*100);
    }
    printQueue(&queue);
    while(!isEmpty(&queue)) {
        printf("%d ", pollQueue(&queue));
    }

}