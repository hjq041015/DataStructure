#include <stdio.h>
#include <stdlib.h>
/**
 * 双向链表
 */
typedef struct Node{
    int element;
    struct Node * prev;
    struct Node * next;
} Node;

/**
 * 初始化链表节点
 * @param head 指向要初始化的节点指针
 *
 * 该函数将节点的前驱和后继指针都设置为NULL，
 * 用于初始化一个空的双向链表节点。
 */
void init(Node * head) {
    head->next = head->prev = NULL;
}


/**
 * 在双向链表的指定位置插入新节点
 * @param head 链表头节点指针
 * @param element 要插入的元素值
 * @param index 插入位置（从1开始计数）
 * @return 成功插入返回1，失败返回0
 */
int insertList(Node * head, int element, int index) {
    // 检查插入位置是否有效
    if (index < 1) {
        return 0;
    }

    // 移动到插入位置的前一个节点
    while (--index) {
        head = head->next;
        if (head == NULL) {
            return 0;
        }
    }

    // 创建新节点
    Node * newNode = malloc(sizeof(struct Node));
    if (newNode == NULL) {
        return 0;
    }
    newNode->element = element;

    // 设置新节点的前后指针关系
    if(head->next) {
        head->next->prev = newNode;
        newNode->next = head->next;
    }else {
       newNode->next = NULL;
    }
    head->next = newNode;
    newNode->prev = head;
    return 1;
}

/**
 * 删除双向链表中指定位置的节点
 * @param head 链表头节点指针
 * @param index 要删除的节点位置（从1开始计数）
 * @return 删除成功返回1，失败返回0
 */
int deleteList(Node * head, int index) {
    // 检查索引有效性，索引必须大于等于1
    if (index < 1) {
        return 0;
    }

    // 遍历到要删除节点的前一个节点
    while(--index) {
        head = head->next;
        if (head == NULL) {
            return 0;
        }
    }

    // 检查要删除的节点是否存在
    if (head->next == NULL) {
        return 0;
    }

    // 执行删除操作，调整前后节点的连接关系
    Node * tmp = head->next;
    if (tmp->next) {
        // 被删除节点有后继节点的情况
        tmp->next->prev = head;
        head->next = tmp->next;
    }else {
        // 被删除节点是最后一个节点的情况
        head->next = NULL;
    }

    // 释放被删除节点的内存
    free(tmp);
    return 1;
}

/**
 * 计算链表的长度
 * @param head 链表头节点指针
 * @return 返回链表中节点的个数（不包括头节点）
 */
int sizeList(Node * head) {
    // 跳过头节点，从第一个有效节点开始计算
    head = head->next;
    int i = 0;
    // 遍历链表，统计节点数量
    while(head) {
        head = head->next;
        i++;
    }
    return i;
}


/**
 * 获取链表中指定位置节点的元素指针
 * @param head 链表头节点指针
 * @param index 要获取元素的位置索引（从1开始）
 * @return 返回指定位置节点元素的指针，如果索引无效则返回NULL
 */
int * getList(Node * head, int index) {
    // 检查索引是否有效
    if (index < 1) {
        return NULL;
    }

    // 遍历链表找到指定位置的前一个节点
    while(--index) {
        head = head->next;
        // 检查是否到达链表末尾
        if (head->next == NULL) {
            return NULL;
        }
    }

    // 返回目标节点元素的地址
    return &head->next->element;
}


/**
 * 在链表中查找指定元素的位置
 * @param head 链表头节点指针
 * @param element 要查找的元素值
 * @return 如果找到元素，返回元素在链表中的位置（从1开始计数）；如果未找到，返回-1
 */
int findList(Node * head, int element) {
    // 跳过头节点，从第一个有效节点开始遍历
    head = head->next;
    int i = 1;

    // 遍历链表查找目标元素
    while(head) {
        if(head->element == element) {
            return i;
        }
        head = head->next;
        i++;
    }

    // 未找到目标元素，返回-1
    return -1;
}



/**
 * 打印链表中的所有元素
 * @param head 链表头节点指针
 *
 * 该函数遍历链表，从第二个节点开始依次打印每个节点的元素值，
 * 最后输出换行符。假设链表使用带头节点的方式存储。
 */
void printList(Node * head) {
    /* 遍历链表，跳过头节点，打印每个节点的元素值 */
    while(head->next) {
        head = head->next;
        printf("%d ",head->element);
    }
    /* 输出换行符结束本次打印 */
    printf("\n");
}


int main(void) {
    Node head;
    init(&head);
    for(int i = 1; i<6; i++) {
        insertList(&head,i*10,i);
    }
    deleteList(&head, 1);
    printList(&head);
    printf("%d\n", sizeList(&head));
    printf("%d\n", *getList(&head,1));
    printf("%d\n", findList(&head,30));

    return 0;
}