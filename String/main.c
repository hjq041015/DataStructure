#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXLEN 255

typedef struct String{
    char * ch;
    int length;
} String;


/**
 * 初始化字符串结构体
 * @param string 指向要初始化的字符串结构体指针
 */
void init(String * string) {
    // 将字符串内容指针置为空，长度置为0，完成初始化
    string->ch = NULL;
    string->length = 0;
}


/**
 * 字符串赋值函数
 * 将给定的字符数组内容复制到String结构体中
 * @param string 目标字符串指针，用于存储复制后的字符串
 * @param charts 源字符数组，提供要复制的字符串内容
 */
void strAssign(String * string, const char * charts) {
    // 计算源字符串长度并限制最大长度
    int len = strlen(charts);
    if (len > MAXLEN) {
        len = MAXLEN;
    }

    // 为目标字符串分配内存空间
    string->ch = malloc(sizeof(char) * (MAXLEN + 1));
    if (string->ch == NULL) {
        printf("内存分配失败");
        exit(0);
    }

    // 复制字符内容到目标字符串（从索引1开始存储）
    for (int i = 1; i <= len; i++) {
        string->ch[i] = charts[i-1];
    }

    // 设置字符串的实际长度
    string->length = len;
}


/**
 * BF算法实现字符串匹配
 * 在主串S中查找模式串T第一次出现的位置
 * @param S 主串指针
 * @param T 模式串指针
 * @return 匹配成功返回第一次匹配的起始位置，匹配失败返回-1
 */
int index_BF(String * S, String * T) {
    int i = 1,j = 1;
    // 使用BF算法进行字符串匹配
    while(i <= S->length && j<= T->length) {
        if(S->ch[i] == T->ch[j]) {
            // 字符匹配成功，继续比较下一个字符
            i++;
            j++;
        } else {
            // 字符匹配失败，主串回溯到下一个位置，模式串重新开始匹配
            i = i - j + 2;
            j = 1;
        }
    }
    // 判断是否匹配成功
    if (j > T->length) {
        // 匹配成功，返回匹配起始位置
        return i - T->length;
    }else {
        // 匹配失败，返回-1
        return -1;
    }
}

void getNext(String * T, int next[]) {
    int j = 0;
    next[0] = 0;
    for(int i = 1; i < T->length; i++) {
        while(j > 0 && T->ch[i] != T->ch[j]) {
            j = next[j-1];
        }
        if (T->ch[i] == T->ch[j]) {
            j++;
        }
        next[i] = j;
    }
}

int Kmp(String * S, String * T, int const next[]) {
    int i = 1,j = 1;
    while(i <= S->length && j <= T->length) {
        if (S->ch[i] == T->ch[j]) {
            i++;
            j++;
        }else {
            j = next[j];
        }
    }
    if (j > T->length) {
        return i - T->length;
    }else {
        return -1;
    }
}


/**
 * 打印字符串函数
 *
 * 该函数用于打印String结构体表示的字符串内容，并在末尾添加换行符
 *
 * @param string 指向String结构体的指针，包含要打印的字符串数据
 */
void printString(String * string) {
    // 循环打印字符串中的每个字符
    for(int i = 1; i <= string->length; i++) {
        putchar(string->ch[i]);
    }
    // 打印换行符
    putchar('\n');
}


/**
 * 销毁字符串对象，释放其占用的内存资源
 * @param string 指向要销毁的字符串对象的指针
 */
void destroyString(String * string) {
    /* 释放字符串内容占用的内存 */
    if(string->ch != NULL) {
        free(string->ch);
    }
    /* 将指针置为空，避免野指针 */
    string->ch = NULL;
    /* 重置字符串长度为0 */
    string->length = 0;
}




int main(void) {
    String  S, T;
    init(&S);
    init(&T);
    strAssign(&S, "ababcabcacbab");
    strAssign(&T, "abcac");
    printf("%d\n",index_BF(&S,&T));
    printString(&S);

    return 0;
}