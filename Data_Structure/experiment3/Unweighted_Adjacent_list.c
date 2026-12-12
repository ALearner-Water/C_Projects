#include <stdio.h>
#include <stdlib.h>
typedef int VType;        // 顶点数据类型
#define MaxINT 0x3f3f3f3f // 无穷远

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

// 邻接表
// 边节点
typedef struct ArcNode
{
    int adjvex;           // 邻接点位置
    int weigth;           // 一条边的权值
    struct ArcNode *next; // 下一个边节点
} ArcNode;

// 头节点
typedef struct VNode
{
    VType data;
    ArcNode *first;
} VNode, AdjList[100]; // 多条链表组成的数组

// 邻接表结构体
typedef struct ALGraph
{
    AdjList adjlist;
    int vexnum;
    int arcnum;
} ALGraph;

// 使用头插法插入节点
void addArc(ALGraph *G, int v, int adv, int w)
{ // 顶点，邻接点，权
    ArcNode *node = (ArcNode *)malloc(sizeof(ArcNode));
    node->adjvex = adv;
    node->weigth = w;
    // 使用头插法插入
    node->next = G->adjlist[v].first;
    G->adjlist[v].first = node;
}

// 构造邻接表
ALGraph *CreateALGraph()
{
    ALGraph *G = (ALGraph *)malloc(sizeof(ALGraph));
    // 初始化顶点和边
    G->vexnum = 7;
    G->arcnum = 9;
    for (int i = 0; i < G->vexnum; i++)
    {
        G->adjlist[i].data = i;     // 顶点的值就是编号i
        G->adjlist[i].first = NULL; // 一开始，每个顶点还没有边，链表为空
    }
    // 添加边
    addArc(G, 0, 1, 1);
    addArc(G, 1, 0, 1);
    addArc(G, 0, 5, 1);
    addArc(G, 5, 0, 1);
    addArc(G, 1, 2, 1);
    addArc(G, 2, 1, 1);
    addArc(G, 1, 6, 1);
    addArc(G, 6, 1, 1);
    addArc(G, 2, 3, 1);
    addArc(G, 3, 2, 1);
    addArc(G, 3, 4, 1);
    addArc(G, 4, 3, 1);
    addArc(G, 3, 6, 1);
    addArc(G, 6, 3, 1);
    addArc(G, 4, 5, 1);
    addArc(G, 5, 4, 1);
    addArc(G, 4, 6, 1);
    addArc(G, 6, 4, 1);
    return G;
}

// 遍历输出
void Traverse(ALGraph *G)
{
    for (int i = 0; i < G->vexnum; i++)
    {
        printf("顶点%d：", G->adjlist[i].data);
        ArcNode *p = G->adjlist[i].first; // p指向当前顶点的边链表头
        while (p != NULL)
        {
            printf("%d(%d) ", p->adjvex, p->weigth);
            p = p->next; // 指针向后移动，关键！
        }
        printf("\n");
    }
}
// DFS遍历  连通图
void DFS(ALGraph *G, int v, int visited[])
{
    printf("%d ", G->adjlist[v].data); // 输出取出的顶点
    visited[v] = 1;                    // 输出后标记1
    ArcNode *p = G->adjlist[v].first;  // 指向下一个节点
    while (p != NULL)
    {
        if (visited[p->adjvex] != 1) // 没被标记就继续递归
        {
            DFS(G, p->adjvex, visited);
        }
        p = p->next; // 被标记就继续找下一个邻接点
    }
}

// 通用DFS遍历
void DFSTraverse(ALGraph *G, int v)
{
    int visited[7] = {0};
    for (int i = 0; i < G->vexnum; i++) // 如果被标记就看下一个顶点
    {
        if (visited[i] != 1) // 找到连通分量
        {
            DFS(G, v, visited); // 对该连通分量DFS
        }
    }
}

int Locate(ALGraph *G, VType v0)
{
    for (int i = 0; i < G->vexnum; i++)
    {
        if (v0 == G->adjlist[i].data)
        {
            return i;
        }
    }
    return -1;
}
// 递归打印
void PrintPath(int Path[], int begin, int end){
    if (Path[end]==-1)
    {
        if (end==begin)
        {
            printf("%d",begin);
        }
        return;
    }
    PrintPath(Path,begin,Path[end]);
    printf("->%d",end);
}

// Dijkstra遍历
void Dijkstra(ALGraph *G, VType v0)
{
    // 跟邻接矩阵一样只是初始化不一样 需要三个辅助数组
    int Path[7];
    int S[7] = {0};
    int dist[7];
    int v = Locate(G, v0);
    // 初始化
    for (int i = 0; i < G->vexnum; i++)
    {
        dist[i] = MaxINT;
        Path[i] = -1;
    }
    ArcNode *node = G->adjlist[v].first;
    while (node != NULL)
    {
        dist[node->adjvex] = node->weigth;
        Path[node->adjvex] = v;
        node = node->next;
    }
    // 将源点放入集合
    Path[v] = -1;
    dist[v] = 0;
    S[v] = 1;
    // 还要找n-1个点
    for (int i = 1; i < G->vexnum; i++)
    {
        // 找最小值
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
            break;
        // 找到之后纳入集合
        S[min_point] = 1;
        // 更新数组
        ArcNode *node = G->adjlist[min_point].first;
        while (node != NULL)
        {
            if (S[node->adjvex] == 0 && dist[min_point] + (node->weigth) < dist[node->adjvex])
            {
                dist[node->adjvex] = dist[min_point] + (node->weigth);
                Path[node->adjvex] = min_point;
            }
            node = node->next;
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

//使用BFS来找无权图的单源最短路径
void BFS_ShortPath(ALGraph *G, VType v0){
    //跟邻接矩阵一样的写法
    int visited[7];
    int dist[7];
    int Path[7];
    //初始化
    for (int i = 0; i < G->vexnum; i++)
    {
        dist[i]=-1;
        Path[i]=-1;
        visited[i]=0;
    }
    //将顶点放入
    int v=Locate(G,v0);
    dist[v]=0;
    Path[v]=-1;
    visited[v]=1;
    //用队列找 先入队顶点
    queue *Q=QueueInit();
    InQueue(Q,v);
    while (Q->front!=Q->rear)
    {
        //出队找邻接点
        int point = DeQueue(Q);
        ArcNode *node = G->adjlist[point].first;
        while (node!=NULL)
        {
            //有邻接点 更新
            if (visited[node->adjvex]!=1)
            {
                int adjpoint = node->adjvex;
                InQueue(Q,adjpoint);
                visited[adjpoint] = 1;
                dist[adjpoint]=dist[point]+1;
                Path[adjpoint]=point;
            }
            node=node->next;
        }
    }
    //打印路径
    for (int i = 0; i < G->vexnum; i++)
    {
        if (i==v) continue;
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
    ALGraph *G = CreateALGraph();
    printf("输出邻接表\n");
    Traverse(G);
    printf("\n邻接表 Dijkstra找最短路径\n");
    Dijkstra(G, 0);
    printf("\n邻接表 BFS无权图找单源最短路径\n");
    BFS_ShortPath(G, 0);
    return 0;
}