#include <stdio.h>
#include <stdlib.h>

// 顺序表实现栈

// 定义栈结构体，用于实现顺序栈
typedef struct StackArray {
    int * array;      // 指向存储栈元素的动态数组
    int capacity;     // 栈的容量，即数组能容纳的最大元素个数
    int top;          // 栈顶指针，指向栈顶元素的下标，初始值为-1表示空栈
} StackArray;

/**
 * 初始化栈
 * @param stack 指向栈结构体的指针
 * @return 成功返回1，失败返回0
 */
int init(StackArray * stack) {
    // 为栈分配初始容量为10的内存空间
    stack->array = malloc(sizeof(int) * 10);
    if (stack->array == NULL) {
        // 内存分配失败
        return 0;
    }
    stack->capacity = 10;  // 设置初始容量为10
    stack->top = -1;       // 初始化栈顶指针为-1，表示空栈
    return 1;              // 初始化成功
}

/**
 * 入栈操作，将元素压入栈顶
 * @param stack 指向栈结构体的指针
 * @param element 要入栈的元素
 * @return 成功返回1，失败返回0
 */
int push(StackArray * stack, int element) {
    // 检查栈是否已满，如果满了则需要扩容
    if (stack->top + 1 == stack->capacity) {
        // 扩容策略：容量增加为原来的1.5倍 (capacity + capacity>>1)
        int newCapacity = stack->capacity + (stack->capacity >> 1);
        // 重新分配内存空间
        int * newArray = realloc(stack->array, sizeof(int) * newCapacity);
        if (newArray == NULL) {
            // 内存重新分配失败
            return 0;
        }
        stack->array = newArray;      // 更新数组指针
        stack->capacity = newCapacity; // 更新容量
    }
    // 将元素放入栈顶位置
    stack->array[stack->top + 1] = element;
    // 更新栈顶指针
    stack->top++;
    return 1; // 入栈成功
}


/**
 * 打印栈中所有元素
 * @param stack 指向栈结构体的指针
 */
void printStack(StackArray * stack) {
    printf("| ");
    // 遍历栈中所有元素并打印
    for(int i = 0; i < stack->top + 1; i++) {
        printf("%d ",stack->array[i]);
    }
    printf("\n");
}

/**
 * 判断栈是否为空
 * @param stack 指向栈结构体的指针
 * @return 空栈返回1(true)，非空栈返回0(false)
 */
_Bool isEmpty(StackArray * stack) {
    // 当栈顶指针为-1时表示栈为空
    return stack->top == -1;
}

/**
 * 出栈操作，弹出栈顶元素
 * @param stack 指向栈结构体的指针
 * @return 成功返回出栈元素值，栈空时返回0
 */
int pop(StackArray * stack) {
    // 检查栈是否为空
    if (isEmpty(stack)) {
        return -1; // 栈空无法出栈
    }
    // 返回栈顶元素，并将栈顶指针下移
    return stack->array[stack->top--];
}



/**
 * 主函数，用于测试栈的基本操作
 */
int main() {
    // 声明一个栈变量
    StackArray stack;
    // 初始化栈
    init(&stack);
    
    // 循环入栈：将10, 20, 30, 40, 50依次入栈
    for(int i = 1; i<6; i++) {
        push(&stack, i*10);
    }
    
    // 打印当前栈中所有元素
    printStack(&stack);
    
    // 循环出栈：将栈中所有元素依次弹出并打印
    while(!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }
    
    printf("\n");
    return 0;
}