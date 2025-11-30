#include <stdio.h>
#include <stdlib.h>
/**
 * 顺序表
 */
typedef struct {
    int * array;  // 顺序表的底层数组
    int capacity; // 顺序表的容量
    int size;     // 顺序表中元素的个数
} ArrayList;


/**
 * 初始化动态数组列表
 * @param arrayList 指向ArrayList结构体的指针
 * @return 成功初始化返回1，内存分配失败返回0
 */
int init(ArrayList * arrayList) {
    // 分配初始容量为10的整型数组内存空间
    arrayList->array = malloc(sizeof(int) * 10);
    if (arrayList->array == NULL) {
        return 0;
    }
    // 设置初始容量和大小
    arrayList->capacity = 10;
    arrayList->size = 0;
    return 1;
}

/**
 * 在顺序表的指定位置插入元素
 * @param arrayList 顺序表指针
 * @param element 要插入的元素
 * @param index 插入位置（从1开始计数）
 * @return 插入成功返回1，失败返回0
 */
int insertList(ArrayList * arrayList, int element, int index) {
    // 检查插入位置是否合法
    if (index < 1 || index > arrayList->size + 1) {
        return 0;
    }

    // 检查是否需要扩容
    if (arrayList->size == arrayList->capacity) {
        // 扩容为原容量的1.5倍
        int newCapacity = arrayList->capacity + (arrayList->capacity >> 1);
        int * newArray = realloc(arrayList->array, sizeof(int) * newCapacity);
        if (newArray == NULL) {
            return 0;
        }
        arrayList->array = newArray;
    }

    // 将插入位置及之后的元素向后移动一位
    for(int i = arrayList->size; i > index -1; --i) {
        arrayList->array[i] = arrayList->array[i-1];
    }

    // 在指定位置插入新元素
    arrayList->array[index - 1] = element;
    arrayList->size++;
    return 1;
}

/**
 * 从顺序表中删除指定位置的元素
 * @param arrayList 顺序表指针
 * @param index 要删除元素的索引位置（从1开始计数）
 * @return 删除成功返回1，删除失败返回0
 */
int deleteList(ArrayList * arrayList, int index) {
    // 将删除位置后的所有元素向前移动一位
    for(int i = index -1 ; i < arrayList->size - 1; ++i) {
        arrayList->array[i] = arrayList->array[i+1];
    }
    // 顺序表长度减1
    arrayList->size--;
    return 1;
}

/**
 * 打印ArrayList中的所有元素
 * @param arrayList 指向ArrayList结构体的指针，包含要打印的数组和大小信息
 */
void printList(ArrayList * arrayList) {
    // 遍历数组并打印每个元素
    for (int i = 0; i < arrayList->size; i++) {
        printf("%d ", arrayList->array[i]);
    }
    printf("\n");
}

/**
 * 获取动态数组的当前元素个数
 * @param arrayList 动态数组指针
 * @return 返回动态数组中当前存储的元素个数
 */
int getSize(ArrayList * arrayList) {
    return arrayList->size;
}

/**
 * 获取ArrayList中指定位置的元素指针
 * @param arrayList ArrayList结构体指针
 * @param index 元素索引（从1开始）
 * @return 成功时返回指向元素的指针，失败时返回NULL
 */
int * getList(ArrayList * arrayList, int index) {
    // 检查索引是否超出有效范围
    if(index < 1 || index > arrayList->size) {
        return NULL;
    }
    // 返回对应索引位置的元素地址
    return &arrayList->array[index - 1];
}

/**
 * 在ArrayList中查找指定元素
 * @param arrayList 指向ArrayList结构体的指针
 * @param element 要查找的元素值
 * @return 如果找到元素，返回元素的位置（从1开始计数）；如果未找到，返回-1
 */
int findList(ArrayList *  arrayList, int element) {
    // 遍历数组列表查找指定元素
    for (int i = 0; i < arrayList->size; ++i) {
        if (arrayList->array[i] == element) {
            return i + 1;
        }
    }
    return -1;
}

int main(void) {

    ArrayList arrayList;
    init(&arrayList);
    insertList(&arrayList,1,1);
    insertList(&arrayList,2,2);
    insertList(&arrayList,3,3);
    printList(&arrayList);
    printf("%d\n", findList(&arrayList,3));
    printf("%d", *getList(&arrayList,2));

    return 0;

}



