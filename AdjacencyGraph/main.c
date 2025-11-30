#include <stdio.h>
#include <stdlib.h>
// 定义图的最大顶点数
#define MaxVertex 10

// 邻接表的边节点结构
typedef struct Node{
    int nextVertex;        // 指向的顶点索引
    struct Node * next;    // 下一个边节点的指针
} Node;

// 邻接表的头节点结构
typedef struct HeadNode{
    char element;          // 顶点存储的数据元素
    Node * next;           // 指向第一条边的指针
} HeadNode;

// 邻接图结构（使用邻接表实现）
typedef struct AdjacencyGraph{
    int vertexCount;       // 当前顶点数量
    int edgeCount;         // 当前边的数量
    HeadNode vertex[MaxVertex];  // 顶点数组
} Graph;

typedef struct QueueNode{
    int element;
    struct QueueNode * next;
} QueueNode;

typedef struct Queue{
    QueueNode * front;
    QueueNode * rear;
} Queue;

_Bool initQueue(Queue * head) {
    QueueNode * node = malloc(sizeof(QueueNode));
    if(node == NULL) return 0;
    head->front = head->rear = node;
    return 1;
}

_Bool offerQueue(Queue * head,int element) {
    QueueNode * node = malloc(sizeof(QueueNode));
    if(node == NULL) return 0;
    node->element = element;
    node->next = NULL;
    head->rear->next = node;
    head->rear = node;
    return 1;
}

_Bool isQueueEmpty(Queue * head) {
    return head->rear == head->front;
}

int pollQueue(Queue * head) {
    QueueNode * node = head->front->next;
    int e = node->element;
    head->front->next = node->next;
    if(node == head->rear) head->rear = head->front;
    free(node);
    return e;
}

// 创建一个空邻接图
Graph * create() {
    // 为图结构分配内存
    Graph * graph = malloc(sizeof(struct AdjacencyGraph));
    if(graph == NULL) return NULL;
    // 初始化顶点数和边数为0
    graph->vertexCount = graph->edgeCount = 0;
    return graph;
}

// 向图中添加一个顶点
void addVertex(Graph * graph, char element) {
    // 检查是否达到最大顶点数限制
    if(graph->vertexCount >= MaxVertex) return;
    // 设置顶点的数据元素
    graph->vertex[graph->vertexCount].element = element;
    // 初始化该顶点的边链表为空
    graph->vertex[graph->vertexCount].next = NULL;
    // 顶点数量递增
    graph->vertexCount++;
}

// 向图中添加一条有向边（从顶点a指向顶点b）
void addEdge(Graph * graph, int a, int b) {
    // 遍历顶点a的边链表，检查边是否已存在
    Node * p = graph->vertex[a].next;
    Node * tail = NULL;
    while(p) {
        // 如果边已存在，直接返回
        if(p->nextVertex == b) return;
        tail = p;
        p = p->next;
    }

    // 创建新的边节点
    Node * newNode = malloc(sizeof(struct Node));
    if (newNode == NULL) return;
    newNode->next = NULL;           // 新节点的next指针初始化为NULL
    newNode->nextVertex = b;         // 设置目标顶点

    // 将新节点插入到边链表的末尾
    if(tail == NULL) {
        // 如果是第一条边，直接连接到头节点
        graph->vertex[a].next = newNode;
    }else {
        // 否则连接到尾节点后面
        tail->next = newNode;
    }

    // 边数量递增
    graph->edgeCount++;
}

// 打印图的邻接表表示
void printGraph(Graph * graph){
    // 遍历每个顶点
    for (int i = 0; i < graph->vertexCount; ++i) {
        // 打印顶点索引和存储的元素
        printf("%d | %c", i, graph->vertex[i].element);
        // 遍历该顶点的所有出边
        Node *node = graph->vertex[i].next;
        while (node) {
            printf(" -> %d", node->nextVertex);  // 打印目标顶点索引
            node = node->next;                    // 移动到下一个边节点
        }
        putchar('\n');  // 换行到下一个顶点
    }
}

/**
 * 深度优先搜索函数，用于在图中查找从起始顶点到目标顶点的路径
 * @param graph 图结构指针
 * @param stratVertex 起始顶点的索引
 * @param endVertex 目标顶点的索引
 * @param visited 访问标记数组，用于记录顶点是否已被访问
 * @return 找到路径返回true，否则返回false
 */
_Bool dfs(Graph * graph, int startVertex, int endVertex, int * visited) {
    // 打印当前访问的顶点，并标记为已访问
    printf("%c ->",graph->vertex[startVertex].element);
    visited[startVertex] = 1;

    // 获取当前顶点的邻接表头节点
    Node * node = graph->vertex[startVertex].next;

    // 如果当前顶点就是目标顶点，返回成功
    if(startVertex == endVertex) return 1;

    // 遍历当前顶点的所有邻接顶点
    while(node) {
        // 如果邻接顶点未被访问过，则递归搜索
        if(!visited[node->nextVertex]) {
            if(dfs(graph,node->nextVertex,endVertex,visited)) {
                return 1;
            }
        }
        node = node->next;
    }

    // 未找到路径，返回失败
    return 0;
}


/**
 * 广度优先搜索算法实现，用于在图中查找从起始顶点到目标顶点的路径
 * @param graph 图结构指针
 * @param startVertex 起始顶点索引
 * @param endVertex 目标顶点索引
 * @param visited 访问标记数组指针
 * @param head 队列头指针
 * @return 找到路径返回true，否则返回false
 */
_Bool bfs(Graph * graph, int startVertex, int endVertex, int * visited, Queue * head) {
    // 将起始顶点加入队列并标记为已访问
    offerQueue(head, startVertex);
    visited[startVertex] = 1;

    // BFS主循环：当队列不为空时继续搜索
    while(!isQueueEmpty(head)) {
        // 取出队列中的下一个顶点
        int next = pollQueue(head);
        printf("%c -> ",graph->vertex[next].element);

        // 遍历当前顶点的所有邻接顶点
        Node * node = graph->vertex[next].next;
        while(node) {
            // 如果找到目标顶点，直接返回成功
            if(node->nextVertex == endVertex) return 1;

            // 如果邻接顶点未被访问过，将其加入队列并标记为已访问
            if(!visited[node->nextVertex]) {
                offerQueue(head,node->nextVertex);
                visited[node->nextVertex] = 1;
            }
            node = node->next;
        }

    }
    // 搜索完成未找到路径，返回失败
    return 0;
}



int main(void) {
    // 创建一个空图
    Graph * graph = create();

    for (int c = 'A'; c <= 'F' ; ++c)
        addVertex(graph, (char) c);
    addEdge(graph, 0, 1);   //A -> B
    addEdge(graph, 1, 2);   //B -> C
    addEdge(graph, 1, 3);   //B -> D
    addEdge(graph, 1, 4);   //D -> E
    addEdge(graph, 4, 5);   //E -> F

    // 打印邻接矩阵的可视化表示
    printGraph(graph);
    int visited[graph->vertexCount];
    for (int i = 0; i < graph->vertexCount; ++i) {
        visited[i] = 0;
    }
    Queue queue;
    initQueue(&queue);
    printf("\n%d",bfs(graph,0,4,visited,&queue));
    return 0;
}
