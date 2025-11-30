#include <stdio.h>
#include <stdlib.h>

typedef struct MaxHeap{
    int * arr;
    int capacity;
    int size;
} Heap;

void init(Heap * heap) {
    heap->size = 0;
    heap->capacity = 10;
    heap->arr = malloc(sizeof(int) * heap->capacity + 1);
    if(heap->arr == NULL) return;
}

/**
 * 向堆中插入一个元素
 * @param heap 指向堆结构的指针
 * @param element 要插入的元素值
 * @return 插入成功返回1，堆满时返回0
 */
_Bool insert(Heap * heap, int element) {
    // 检查堆是否已满
    if(heap->size >= heap->capacity) return 0;

    // 将新元素插入到堆的末尾位置
    int index = ++heap->size;

    // 向上调整堆结构，维护最大堆性质
    while(index > 1 && element > heap->arr[index / 2]) {
        heap->arr[index] = heap->arr[index / 2];
        index /= 2;
    }

    // 将元素放置到正确位置
    heap->arr[index] = element;
    return 1;
}


/**
 * 从堆中删除并返回最大元素（假设是最大堆）
 * @param heap 指向堆结构的指针
 * @return 返回被删除的最大元素
 */
int delete(Heap * heap) {
    // 保存堆顶元素（最大值）
    int max = heap->arr[1];
    // 取最后一个元素，并将堆大小减1
    int e = heap->arr[heap->size--];
    int index = 1;

    // 向下调整堆结构，维持堆性质
    while (index * 2 <= heap->size) {
        // 找到较大的子节点
        int child = index * 2;
        if(child < heap->size && heap->arr[child] < heap->arr[child + 1]) {
            child += 1;
        }
        // 如果当前元素大于等于子节点中的较大者，则调整结束
        if (e >= heap->arr[child]) {
            break;
        }else {
            // 否则将较大子节点上移
            heap->arr[index] = heap->arr[child];
        }
        // 继续向下检查
        index = child;
    }
    // 将最后一个元素放到合适的位置
    heap->arr[index] = e;
    return max;
}

int main(void) {
    Heap heap;
    init(&heap);
    insert(&heap, 5);
    insert(&heap, 2);
    insert(&heap, 3);
    insert(&heap, 7);
    insert(&heap, 6);
    for (int i = 0; i < 5; ++i) {
        printf("%d ", delete(&heap));
    }
    return 0;
}
