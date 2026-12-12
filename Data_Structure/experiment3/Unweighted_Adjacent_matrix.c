#include <stdio.h>
#include <stdlib.h>
#define MaxINT 0x3f3f3f3f // 无穷远
typedef int VType;        // 顶点数据类型

// 队列
typedef struct Node
{
    VType data;
    struct Node *next;
} Node;

typedef struct queue
{
    Node *front;
    Node *rear;
} queue;

// 初始化
queue *QueueInit()
{
    queue *Q = (queue *)malloc(sizeof(queue));
    Node *node = (Node *)malloc(sizeof(Node));
    node->next = NULL;
    Q->front = Q->rear = node;
    return Q;
}
// 入队
void InQueue(queue *Q, VType e)
{
    Node *node = (Node *)malloc(sizeof(Node));
    node->data = e;
    node->next = NULL;
    Q->rear->next = node;
    Q->rear = node;
}
// 出队
VType DeQueue(queue *Q)
{
    Node *node = Q->front->next;
    VType v = node->data;
    Q->front->next = node->next;
    if (Q->rear == node)
    {
        Q->rear = Q->front;
    }
    free(node);
    return v;
}

// 邻接矩阵
typedef struct AMGraph
{
    VType vexs[100];    // 顶点表
    int arcs[100][100]; // 邻接矩阵
    int vexnum;         // 顶点数和边数
    int arcnum;
} AMGraph;

// 构造邻接矩阵
AMGraph *CreateAMGraph()
{
    AMGraph *G = (AMGraph *)malloc(sizeof(AMGraph));
    // 创建之后需要初始化
    G->vexnum = 7;
    G->arcnum = 9;
    // 初始化顶点表
    for (int i = 0; i < G->vexnum; i++)
    {
        G->vexs[i] = i;
    }
    // 初始化邻接矩阵
    for (int i = 0; i < G->vexnum; i++)
    {
        for (int j = 0; j < (G->vexnum); j++)
        {
            G->arcs[i][j] = MaxINT;
        }
    }
    // 填入边
    G->arcs[0][1] = 1;
    G->arcs[1][0] = 1;
    G->arcs[0][5] = 1;
    G->arcs[5][0] = 1;

    G->arcs[1][2] = 1;
    G->arcs[2][1] = 1;
    G->arcs[1][6] = 1;
    G->arcs[6][1] = 1;

    G->arcs[2][3] = 1;
    G->arcs[3][2] = 1;

    G->arcs[3][4] = 1;
    G->arcs[4][3] = 1;
    G->arcs[3][6] = 1;
    G->arcs[6][3] = 1;

    G->arcs[4][5] = 1;
    G->arcs[5][4] = 1;
    G->arcs[4][6] = 1;
    G->arcs[6][4] = 1;
    return G;
}

void Traverse(AMGraph *G)
{
    // 打印表头，先空一格对齐
    printf("\t");
    for (int i = 0; i < G->vexnum; i++)
    {
        printf("%d\t", G->vexs[i]);
    }
    printf("\n");

    for (int i = 0; i < G->vexnum; i++)
    {
        printf("%d\t", G->vexs[i]);
        for (int j = 0; j < G->vexnum; j++)
        {
            if (G->arcs[i][j] == MaxINT)
            {
                printf("MAX\t");
            }
            else
            {
                printf("%d\t", G->arcs[i][j]);
            }
        }
        printf("\n");
    }
}
// BFS遍历
void BFS(AMGraph *G, int v, int visited[])
{
    // 用队列装邻接点
    queue *Q=QueueInit();
    printf("%d ", G->vexs[v]);
    visited[v] = 1;
    InQueue(Q,v);
    // 队不为空就还有点
    while (Q->rear!=Q->front)
    {
        int cur = DeQueue(Q); // 出队找邻接点
        for (int i = 0; i < G->vexnum; i++)
        {
            if (G->arcs[cur][i] != MaxINT && visited[i] != 1)
            {
                printf("%d ", G->vexs[i]); // 输出
                visited[i] = 1;
                InQueue(Q,i); // 入队
            }
        }
    }
}
// BFS通用遍历
void BFSTraverse(AMGraph *G)
{
    int visited[7] = {0};
    for (int i = 0; i < G->vexnum; i++)
    {
        if (visited[i] != 1)
        {
            BFS(G, i, visited);
        }
    }
}

// 获得数组下标
int Locate(AMGraph *G, VType v)
{
    for (int i = 0; i < G->vexnum; i++)
    {
        if (G->vexs[i] == v)
        {
            return i;
        }
    }
    return -1;
}

// 递归打印
void PrintPath(int Path[], int begin, int end)
{
    if (Path[end] == -1)
    {
        if (begin == end)
            printf("%d", end);
        else
            printf("不可达");
        return;
    }
    PrintPath(Path, begin, Path[end]);
    printf("->%d", end);
}

// Dijkstra算法遍历
void Dijkstra(AMGraph *G, VType v0)
{
    // 需要3个辅助数组  path 记录前驱节点，方便后续遍历  dist 记录最短距离  s  记录是否找到最短路径
    int Path[7];
    int S[7];
    int dist[7];
    int v = Locate(G, v0);
    // 对数组做初始化
    for (int i = 0; i < G->vexnum; i++)
    {
        S[i] = 0;                // 都未纳入
        dist[i] = G->arcs[v][i]; // 将初始距离写入
        if (dist[i] != MaxINT)
        {
            Path[i] = v; // 有边则有前驱
        }
        else
        {
            Path[i] = -1;
        }
    }
    S[v] = 1; // 将顶点纳入
    dist[v] = 0;
    Path[v] = -1;
    // 开始选点  还有n-1个点未选
    for (int i = 1; i < G->vexnum; i++)
    {
        // 找距离不为零但是dist最小的
        int min = MaxINT;
        int min_point = -1;
        for (int j = 0; j < G->vexnum; j++)
        {
            if (S[j] == 0 && dist[j] < min)
            {
                min = dist[j];
                min_point = j;
            }
        }
        if (min_point == -1)
            break; // 剩下点全部不可达，直接退出循环
        // 找到后将点纳入集合，更新各数组
        S[min_point] = 1;
        // 松弛
        for (int k = 0; k < G->vexnum; k++)
        {
            // 更新不在集合且dist会更小的点
            if (S[k] == 0 && G->arcs[min_point][k] != MaxINT)
            {
                // 经过该点过另一点的距离比原来的距离要短
                if (G->arcs[min_point][k] + min < dist[k])
                {
                    dist[k] = G->arcs[min_point][k] + min;
                    Path[k] = min_point;
                }
            }
        }
    }
    // 查找完毕，输出结果
    for (int i = 0; i < G->vexnum; i++)
    {
        // 使用递归函数进行打印
        if (i == v)
            continue;
        printf("%d -> %d 边数 %d 路径：", v, i, dist[i]);
        if (dist[i] == -1)
        {
            printf("不可达\n");
            continue;
        }
        PrintPath(Path, v, i);
        printf("\n");
    }
}

// 使用BFS来找无权图的单源最短路径
void BFS_ShortPath(AMGraph *G, VType v0){
    //也是需要3个辅助数组在记录相应信息
    int v=Locate(G,v0);
    int dist[7];
    int Path[7];
    int visited[7];
    //对数组做初始化
    for (int i = 0; i < G->vexnum; i++)
    {
        dist[i]=-1;
        Path[i]=-1;
        visited[i]=0;
    }
    //放入节点  用队
    dist[v]=0;
    Path[v]=-1;
    visited[v]=1;
    queue *Q=QueueInit();
    InQueue(Q,v);
    while (Q->front!=Q->rear)
    {
        //开始出队入队找邻接点然后更新距离和path
        int dequeue=DeQueue(Q);
        for (int i = 0; i < G->vexnum; i++)
        {
            if (visited[i]!=1&&G->arcs[dequeue][i]!=MaxINT)
            {
                //符合条件入队然后更新距离和path
                InQueue(Q,i);
                dist[i]=dist[dequeue]+1;
                Path[i]=dequeue;
                visited[i]=1;
            }
        }
    }
    //开始遍历
    for (int i = 0; i < G->vexnum; i++)
    {
        //使用递归函数进行打印
        if (i == v)
            continue;
        printf("%d -> %d 边数 %d 路径：", v, i, dist[i]);
        if (dist[i] == -1)
        {
            printf("不可达\n");
            continue;
        }
        PrintPath(Path, v, i);
        printf("\n");
    }
}

int main()
{
    AMGraph *G = CreateAMGraph();
    printf("输出邻接矩阵\n");
    Traverse(G);
    printf("\n邻接矩阵 BFS遍历\n");
    int visited_BFS[7] = {0};
    BFS(G, 0, visited_BFS);
    printf("\n邻接矩阵 Dijkstra找无权图最短路径\n");
    Dijkstra(G, 0);
    printf("\n邻接矩阵 BFS无权图找单源最短路径\n");
    BFS_ShortPath(G,0);
    return 0;
}