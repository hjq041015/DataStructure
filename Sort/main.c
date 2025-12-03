#include <stdio.h>
#include <stdlib.h>

/**
 * 冒泡排序函数
 * 该函数使用冒泡排序算法对整型数组进行升序排列
 *
 * @param arr 待排序的整型数组
 * @param size 数组中元素的个数
 */
void bubbleSort(int arr[], int size) {
    // 外层循环控制排序轮数，最多需要size-1轮
    for(int i = 0; i < size - 1; i++) {
        int flag = 1;  // 优化标志，用于检测本轮是否发生交换

        // 内层循环进行相邻元素比较和交换
        // 每轮结束后最大元素会"冒泡"到末尾，所以比较范围逐渐缩小
        for (int j = 0; j < size - 1 - i; ++j) {
            if(arr[j] > arr[j+1]) {
                flag = 0;  // 发生交换，标记为0

                // 交换相邻两个元素
                int tmp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = tmp;
            }
        }

        // 如果本轮没有发生任何交换，说明数组已经有序，可以提前结束
        if(flag) break;
    }
}


/**
 * 快速排序函数，对数组进行原地排序
 * @param arr 待排序的整数数组
 * @param start 排序区间的起始索引
 * @param end 排序区间的结束索引
 */
void quickSort(int arr[], int start, int end) {
    if(start > end) return;

    // 初始化双指针和基准值
    int left = start, right = end, pivot = arr[start];

    // 双指针相遇前进行分区操作
    while(left < right) {
        // 从右向左找到小于等于基准值的元素
        while(left < right && arr[right] > pivot) {
            right--;
        }
        arr[left] = arr[right];

        // 从左向右找到大于基准值的元素
        while(left < right && arr[left] < pivot) {
            left++;
        }
        arr[right] = arr[left];
    }

    // 将基准值放到正确位置
    arr[left] = pivot;

    // 递归排序基准值左侧区间
    quickSort(arr,start,left - 1);

    // 递归排序基准值右侧区间
    quickSort(arr,left + 1, end);
}

/**
 * 二分查找函数
 * 在已排序的数组中查找目标值应该插入的位置
 * @param left 查找范围的左边界
 * @param right 查找范围的右边界
 * @param arr 已排序的数组
 * @param target 目标值
 * @return 返回目标值应该插入的位置索引
 */
int binarySearch(int left, int right, int arr[], int target) {
    // 当左边界小于等于右边界时继续查找
    while(left <= right) {
        // 计算中间位置
        int mid = (left + right) / 2;
        // 如果找到目标值，返回其位置
        if(target == arr[mid]) return mid ;
        // 如果目标值大于中间值，在右半部分查找
        else if(target > arr[mid]) {
            left = mid + 1;
        }
        // 如果目标值小于中间值，在左半部分查找
        else {
            right = mid - 1;
        }
    }
    // 返回目标值应插入的位置
    return left;
}

/**
 * 优化版插入排序函数
 * 使用二分查找确定插入位置，减少比较次数
 * @param arr 待排序的整型数组
 * @param size 数组元素个数
 */
void insertSortPlus(int arr[], int size) {
    // 从第二个元素开始逐个插入排序
    for (int i = 1; i < size; ++i) {
        // 保存当前要插入的元素
        int tmp = arr[i];
        // 使用二分查找确定插入位置
        int j = binarySearch(0, i-1, arr, tmp);
        // 将插入位置后的元素依次后移
        for (int k = i; k > j; --k) {
            arr[k] = arr[k - 1];
        }
        // 将元素插入到正确位置
        arr[j] = tmp;
    }
}

/**
 * 标准插入排序函数
 * 通过线性查找确定插入位置
 * @param arr 待排序的整型数组
 * @param size 数组元素个数
 */
void insertSort(int arr[], int size) {
    // 从第二个元素开始逐个插入排序
    for (int i = 1; i < size; ++i) {
        // 保存当前要插入的元素
        int tmp = arr[i];
        // 从当前位置开始向前查找插入位置
        int j = i;
        // 当未到达数组开头且前一个元素大于当前元素时继续向前
        while(j > 0 && arr[j - 1] > tmp) {
            // 将较大元素向后移动一位
            arr[j] = arr[j - 1];
            j--;
        }
        // 将元素插入到正确位置
        arr[j] = tmp;
    }
}

/**
 * 希尔排序函数
 * @param arr 待排序的整型数组
 * @param size 数组的大小
 *
 * 该函数使用希尔排序算法对数组进行升序排列。希尔排序是插入排序的一种改进版本，
 * 通过将数组分成若干个子序列来进行排序，逐步缩小子序列间的间隔，最终完成整个数组的排序。
 */
void shellSort(int arr[], int size) {
    // 初始化间隔值为数组长度的一半
    int delta = size / 2;

    // 当间隔大于等于1时继续排序过程
    while(delta >= 1) {
        // 对每个子序列进行插入排序
        for (int i = delta; i < size; ++i) {
            // 保存当前要插入的元素
            int tmp = arr[i];
            int j = i;

            // 在已排序序列中找到合适插入位置
            while(j >= delta && arr[j-delta] > tmp) {
                arr[j] = arr[j-delta];
                j -= delta;
            }

            // 将元素插入到正确位置
            arr[j] = tmp;
        }

        // 缩小间隔值，进行下一轮排序
        delta = delta / 2;
    }
}


/**
 * 选择排序函数
 * 该函数使用选择排序算法对整型数组进行升序排序
 *
 * @param arr 待排序的整型数组
 * @param size 数组中元素的个数
 */
void selectSort(int arr[], int size) {
    // 外层循环控制排序轮数，每轮确定一个最小元素的位置
    for (int i = 0; i < size - 1; ++i) {
        int min = i;
        // 内层循环在未排序部分中寻找最小元素的索引
        for (int j = i; j < size; ++j) {
            if (arr[j] < arr[min]) {
                min = j;
            }
        }
        // 将找到的最小元素与当前轮次的第一个元素交换位置
        int tmp = arr[i];
        arr[i] = arr[min];
        arr[min] = tmp;
    }
}

/**
 * 交换两个整数的值
 * @param a 指向第一个整数的指针
 * @param b 指向第二个整数的指针
 */
void swap(int *a, int *b) {
    // 使用临时变量交换两个指针所指向的值
    int tmp = *a;
    *a = *b;
    *b = tmp;
}


/**
 * @brief 调整数组使其满足堆的性质
 * @param arr 待调整的数组
 * @param start 起始节点索引
 * @param end 结束节点索引
 *
 * 该函数从指定的起始位置开始，向下调整堆结构，
 * 确保以start为根的子树满足最大堆的性质
 */
void makeHeap(int * arr, int start, int end) {
    // 当存在左子节点时继续循环
    while(start * 2 + 1 <= end) {
        int child = start * 2 + 1;

        // 选择较大的子节点
        if(child + 1 <= end && arr[child + 1] > arr[child]) {
            child += 1;
        }

        // 如果子节点大于父节点，则进行交换
        if(arr[child] > arr[start]) {
            swap(&arr[start],&arr[child]);
        }

        // 继续向下调整
        start = child;
    }
}


/**
 * 堆排序函数
 * @param arr 待排序的整型数组指针
 * @param size 数组元素个数
 * @return 无返回值
 */
void heapSort(int * arr, int size) {
    // 构建初始堆，从最后一个非叶子节点开始向上调整
    for (int i = size / 2 - 1; i >= 0; --i) {
        makeHeap(arr,i,size - 1);
    }

    // 依次将堆顶元素与末尾元素交换，并重新调整堆
    for (int j = size - 1; j >= 0; --j) {
        swap(&arr[j], &arr[0]);
        makeHeap(arr,0,j-1);
    }
}

/**
 * @brief 归并排序中的合并函数，将两个已排序的子数组合并成一个有序数组
 * @param arr 待合并的数组指针
 * @param left 左边界索引
 * @param right 右边界索引
 * @param mid 中间分割点索引，左子数组为[left, mid]，右子数组为[mid+1, right]
 */
void merge(int *arr, int left, int right, int mid) {
    int i = left;
    int j = mid + 1;
    int k = 0;
    int size = right - left + 1;
    int * tmp = malloc(sizeof(int) *size);

    // 合并两个有序子数组到临时数组中
    while(i <= mid && j <= right) {
        if(arr[i] < arr[j]) {
            tmp[k++] = arr[i++];
        } else {
            tmp[k++] = arr[j++];
        }
    }

    // 处理左子数组剩余元素
    while(i <= mid) {
        tmp[k++] = arr[i++];
    }

    // 处理右子数组剩余元素
    while (j <= right) {
        tmp[k++] = arr[j++];
    }

    // 将临时数组中的合并结果复制回原数组
    for (int t = 0; t < size; ++t) {
        arr[left + t] = tmp[t];
    }
    free(tmp);
}


/**
 * 归并排序函数，使用分治法对数组进行递归排序
 * @param arr 待排序的整型数组指针
 * @param left 排序区间的左边界索引
 * @param right 排序区间的右边界索引
 *
 * 该函数通过递归将数组分解为更小的子数组，然后合并已排序的子数组来实现排序
 */
void mergeSort(int * arr,int left, int right) {
    // 递归终止条件：当左边界大于等于右边界时，表示子数组只有一个元素或为空
    if(left >= right) return;

    // 计算中间位置，将数组分为两个子数组
    int mid = (left + right) / 2;

    // 递归排序左半部分
    mergeSort(arr,left,mid);

    // 递归排序右半部分
    mergeSort(arr,mid + 1,right);

    // 合并两个已排序的子数组
    merge(arr,left,right,mid);
}





int main(void) {
    int arr[] = {3,5,7,2,9,0,6,1,8,4};
    mergeSort(arr,0,9);
    for (int i = 0; i < 10; ++i) {
        printf("%d ",arr[i]);
    }
    return 0;
}
