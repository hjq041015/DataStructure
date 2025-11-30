#include <stdio.h>
#include <stdlib.h>

// 定义图的最大顶点数
#define MaxVertex 5

// 邻接矩阵图结构体定义
typedef struct AdjMatrixGraph {
    int vertexCount;                        // 当前顶点数量
    int edgeCount;                          // 当前边的数量
    int adjMatrix[MaxVertex][MaxVertex];    // 邻接矩阵，存储顶点间的连接关系
    char data[MaxVertex];                   // 存储顶点数据（字符）
} Graph;

// 创建空的邻接矩阵图
// 返回值：成功返回图指针，失败返回NULL
Graph * create() {
    // 为图结构分配内存
    Graph * graph = malloc(sizeof(struct AdjMatrixGraph));
    if(graph == NULL) return NULL;  // 内存分配失败检查

    // 初始化顶点数和边数为0
    graph->edgeCount = graph->vertexCount = 0;

    // 初始化邻接矩阵，所有元素设为0（表示无边）
    for(int i = 0; i < MaxVertex; i++) {
        for(int j = 0; j < MaxVertex; j++) {
            graph->adjMatrix[i][j] = 0;
        }
    }
    return graph;
}

// 释放图的内存空间
// 参数：graph - 要释放的图指针
void freeGraph(Graph * graph) {
    if(graph != NULL) {
        free(graph);  // 释放图结构体内存
        graph = NULL; // 避免悬空指针
    }
}

// 向图中添加顶点
// 参数：graph - 图指针，element - 要添加的顶点数据（字符）
void addVertex(Graph * graph, char element) {
    // 检查是否达到最大顶点数限制
    if(graph->vertexCount >= MaxVertex) return;

    // 将顶点数据存入数组，并增加顶点计数
    graph->data[graph->vertexCount++] = element;
}

// 向图中添加有向边（从顶点a指向顶点b）
// 参数：graph - 图指针，a - 起始顶点索引，b - 目标顶点索引
void addEdge(Graph * graph, int a, int b) {
    // 检查该边是否已存在，避免重复添加
    if(graph->adjMatrix[a][b] == 0) {
        // 在邻接矩阵中设置边的存在（a->b设为1）
        graph->adjMatrix[a][b] = 1;
        // 增加边的计数
        graph->edgeCount++;
    }
}

// 打印邻接矩阵图的图形化表示
// 参数：graph - 图指针
void printGraph(Graph * graph){
    // 外层循环控制行，从-1开始是为了打印顶点标签行
    for (int i = -1; i < graph->vertexCount; ++i) {
        // 内层循环控制列，从-1开始是为了打印顶点标签列
        for (int j = -1; j < graph->vertexCount; ++j) {
            if(j == -1 && i == -1)
                printf(" ");      // 左上角空格
            else if(j == -1)
                printf("%c", 'A' + i);      // 打印行标签（起始顶点）
            else if(i == -1)
                printf("%3c", 'A' + j);     // 打印列标签（目标顶点）
            else
                printf("%3d", graph->adjMatrix[i][j]);  // 打印邻接矩阵值
        }
        putchar('\n');  // 换行
    }
}

int main(void) {
    // 创建一个空图
    Graph * graph = create();

    // 添加4个顶点：A、B、C、D
    for(int i = 'A'; i <= 'D'; ++i) {
        addVertex(graph,(char)i);
    }

    // 添加有向边，构建图结构
    addEdge(graph, 0, 1);   // A -> B
    addEdge(graph, 1, 2);   // B -> C
    addEdge(graph, 2, 3);   // C -> D
    addEdge(graph, 3, 0);   // D -> A
    addEdge(graph, 2, 0);   // C -> A

    // 打印邻接矩阵的可视化表示
    printGraph(graph);

    // 释放图内存
    freeGraph(graph);

    return 0;
}
