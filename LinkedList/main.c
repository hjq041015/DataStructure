#include <stdio.h>
#include <stdlib.h>
/**
 * 单向链表
 */
typedef struct Node{
    int element;
    struct Node * next;
} Node;


/**
 * 初始化链表节点
 * @param head 指向要初始化的节点指针
 *
 * 该函数将节点的next指针设置为NULL，表示这是一个空链表的头节点
 */
void init(Node * head) {
   head->next = NULL;
}

/**
 * 在链表指定位置插入新节点
 * @param head 链表头节点指针
 * @param element 要插入的元素值
 * @param index 插入位置的索引（从1开始）
 * @return 成功插入返回1，失败返回0
 */
int insertList(Node * head, int element, int index) {
    // 检查索引有效性
    if (index < 1) {
        return 0;
    }

    // 遍历到指定位置的前一个节点
    while(--index) {
        head = head->next;
        if (head == NULL) {
            return 0;
        }
    }

    // 创建新节点并插入到链表中
    Node * node = malloc(sizeof(struct Node));
    if (node == NULL) {
        return 0;
    }
    node->next = head->next;
    node->element = element;
    head->next = node;
    return 1;
}



/**
 * 删除链表中指定位置的节点
 * @param head 链表头节点指针
 * @param index 要删除的节点位置（从1开始计数）
 * @return 删除成功返回1，删除失败返回0
 */
int deleteList(Node * head, int index) {
    // 检查索引有效性，索引必须大于等于1
    if (index < 1) {
        return 0;
    }

    // 遍历到要删除节点的前一个节点
    while(--index) {
        head = head->next;
        // 如果提前到达链表末尾，说明索引超出范围
        if (head == NULL) {
            return 0;
        }
    }

    // 检查要删除的节点是否存在
    if (head->next == NULL) {
        return 0;
    }

    // 执行删除操作，将目标节点从链表中移除并释放内存
    Node * tmp = head->next;
    head->next = tmp->next;
    free(tmp);
    return 1;
}


/**
 * 获取链表中指定位置节点的元素指针
 * @param head 链表头节点指针
 * @param index 要获取元素的位置索引（从1开始）
 * @return 成功时返回指向元素的指针，失败时返回NULL
 */
int * getList(Node * head, int index) {
    // 检查索引有效性
    if(index < 1) {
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
        if (head->element == element) {
            return i;
        }
        head = head->next;
        i++;
    }

    // 未找到目标元素，返回-1
    return -1;
}


/**
 * 计算链表的长度
 * @param head 链表头节点指针
 * @return 链表中节点的个数
 */
int sizeList(Node * head) {
    // 跳过头节点，从第一个有效节点开始计数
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
 * 打印链表中的元素
 * @param head 链表头节点指针
 *
 * 该函数遍历链表并打印除头节点外的所有元素值
 */
void printList(Node * head) {
    // 遍历链表，跳过头节点，打印后续所有节点的元素值
    while(head->next) {
        head = head->next;
        printf("%d ", head->element);
    }
    printf("\n");
}


int main(void) {
    Node head;
    init(&head);
    for(int i = 1; i <= 4; i++ ) {
        insertList(&head,i*10,i);
    }
    deleteList(&head,2);
    printf("%d\n", *getList(&head,3));
    printList(&head);
    printf("%d\n", findList(&head,10));
    printf("%d", sizeList(&head));
    return 0;
}
