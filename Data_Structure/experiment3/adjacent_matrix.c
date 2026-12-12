#include <stdio.h>
#include <stdlib.h>
#define MaxINT 0x3f3f3f3f // 无穷远
typedef int VType;  //顶点数据类型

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

// 栈
typedef struct stack
{
    VType data;
    struct stack *next;
} node, *stack;

// 初始化
stack StackInit()
{
    stack S = (node *)malloc(sizeof(node));
    S->next = NULL;
    return S;
}
// 入栈
void Push(stack S, VType e)
{
    node *q = (node *)malloc(sizeof(node));
    q->data = e;
    q->next = S->next;
    S->next = q;
}
// 出栈
VType Pop(stack S)
{
    node *q = S->next;
    VType v = q->data;
    S->next = q->next;
    free(q);
    return v;
}

//邻接矩阵
typedef struct AMGraph
{
    VType vexs[100];    //顶点表
    int arcs[100][100];  //邻接矩阵
    int vexnum;  //顶点数和边数
    int arcnum;
}AMGraph;

//构造邻接矩阵
AMGraph* CreateAMGraph(){
    AMGraph *G=(AMGraph*)malloc(sizeof(AMGraph));
    //创建之后需要初始化
    G->vexnum=7;
    G->arcnum=9;
    //初始化顶点表
    for (int i = 0; i < G->vexnum; i++)
    {
        G->vexs[i]=i;
    }
    //初始化邻接矩阵
    for (int i = 0; i < G->vexnum; i++)
    {
        for (int j = 0; j < (G->vexnum); j++)
        {
            G->arcs[i][j] = MaxINT;
        }
    }
    // 填入边
    G->arcs[0][1] = 28;
    G->arcs[1][0] = 28;
    G->arcs[0][5] = 10;
    G->arcs[5][0] = 10;

    G->arcs[1][2] = 16;
    G->arcs[2][1] = 16;
    G->arcs[1][6] = 14;
    G->arcs[6][1] = 14;

    G->arcs[2][3] = 12;
    G->arcs[3][2] = 12;

    G->arcs[3][4] = 22;
    G->arcs[4][3] = 22;
    G->arcs[3][6] = 18;
    G->arcs[6][3] = 18;

    G->arcs[4][5] = 25;
    G->arcs[5][4] = 25;
    G->arcs[4][6] = 24;
    G->arcs[6][4] = 24;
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
            if (G->arcs[i][j]==MaxINT)
            {
                printf("MAX\t");
            }
            else{
            printf("%d\t", G->arcs[i][j]);
            }
        }
        printf("\n");
    }
}

//DFS 连通图
void DFS(AMGraph* G,int v,int visited[]){
    printf("%d ",G->vexs[v]);   //输出顶点
    visited[v]=1;           //输出后标记为1
    for (int i = 0; i < G->vexnum; i++)
    {
        if (G->arcs[v][i]!=MaxINT&&visited[i]!=1)   //没被标记且有边
        {
            DFS(G,i,visited);
        }
    }
}

//DFS通用遍历
void DFSTraverse(AMGraph *G,int v){
    int visited[7]={0};
    for (int i = 0; i < G->vexnum; i++)
    {
        if (visited[i]!=1)
        {
            DFS(G,v,visited);
        }     
    }
}

//BFS遍历
void BFS(AMGraph* G,int v,int visited[]){
    //用队列装邻接点
    printf("%d ",G->vexs[v]);
    visited[v]=1;
    queue *Q=QueueInit();
    InQueue(Q,v);
    //队不为空就还有点
    while (Q->front!=Q->rear)
    {
        int cur=DeQueue(Q); //出队找邻接点
        for (int i = 0; i < G->vexnum; i++)
        {
            if (G->arcs[cur][i]!=MaxINT&&visited[i]!=1)
            {
                printf("%d ",G->vexs[i]);   //输出
                visited[i]=1;
                InQueue(Q,i);   //入队
            }
        }
    }
}
//BFS通用遍历
void BFSTraverse(AMGraph* G){
    int visited[7]={0};
    for (int i = 0; i < G->vexnum; i++)
    {
        if (visited[i]!=1)
        {
        BFS(G,i,visited);
        }
    }
}

//获得数组下标
int Locate(AMGraph *G,VType v){
    for (int i = 0; i < G->vexnum; i++)
    {
        if (G->vexs[i]==v)
        {
            return i;
        }
    }
    return -1;
}
//Prim算法
void Prim(AMGraph *G,VType v0){
    int sum =0; //定义总权
    // 创建辅助数组
    struct
    {
        VType v;     // 顶点
        int lowcast; // 到树的最短距离 =0代表已经纳入树
    } closedge[100]; // 该点到树的距离

    // 定位顶点并做初始化
    int point=Locate(G,v0);
    for (int i = 0; i < G->vexnum; i++)
    {
        closedge[i].v=v0;   //每个点到集合的最短点
        closedge[i].lowcast=G->arcs[point][i];  //两点之间的距离
    }
    //顶点加入集合
    closedge[point].lowcast=0;
    //开始不断找点 循环n-1次
    for (int j = 1; j < G->vexnum ; j++)
    {
        int min =MaxINT;
        int min_point=-1;   //最小值下标
        //循环找最小lowcast
        for (int k = 0; k < G->vexnum; k++)
        {
            if (closedge[k].lowcast!=0&&closedge[k].lowcast<min)
            {
                min=closedge[k].lowcast;
                min_point=k;
            }
        }
        //找到后将该点加入集合
        closedge[min_point].lowcast=0;
        sum+=min;
        printf("%d -- %d  %d\n",closedge[min_point].v,G->vexs[min_point],min);
        // 更新closedge数组
        for (int w = 0; w < G->vexnum; w++)
        {
            if (closedge[w].lowcast != 0)
            {
                //找到比离集合更近的权
                if (closedge[w].lowcast > G->arcs[min_point][w])
                {
                    closedge[w].lowcast=G->arcs[min_point][w];
                    closedge[w].v=G->vexs[min_point];
                }
            }
        }
    }
    printf("总权值为%d",sum);
}

// Kruskal算法
//构造边结构体存边
typedef struct 
{
    VType Head;
    VType Tail;
    int lowcost;
}Edge;

//查找两个点是否是同一个父亲 是否在一个连通分量
VType Find(VType VexSet[],VType v0){    //VexSet[v]存的是v的父亲节点
    if (VexSet[v0]!=v0)     //父节点不是自己  有节点相连
    {
        VexSet[v0]=Find(VexSet,VexSet[v0]); //不断递归找到根
    }
    return VexSet[v0];
}

void Kruskal(AMGraph *G){
    //创建边集数组和并查集数组
    int sum=0;
    Edge edge[9];
    int edge_point=0;
    VType VexSet[7];
    //初始化两个数组
    for (int i = 0; i < G->vexnum; i++)
    {
        for (int j = i+1; j < G->vexnum; j++)   //只取上三角的元素
        {
            if (G->arcs[i][j]!=MaxINT)  //有边
            {
                //存储边信息
                edge[edge_point].Head=G->vexs[i];
                edge[edge_point].Tail=G->vexs[j];
                edge[edge_point].lowcost=G->arcs[i][j];
                edge_point++;
            }
        }
        VexSet[i]=i;    //初始状态每个节点的根都是自己
    } 
    //n-1条边
    for (int i = 1; i < G->vexnum; i++)
    {   
        //开始找最小权
        int min=MaxINT;
        int min_point=-1;
        for (int j = 0; j < edge_point; j++)
        {
            if (min>edge[j].lowcost&&Find(VexSet,edge[j].Head)!=Find(VexSet,edge[j].Tail))  //不是同一个连通分量且边最小
            {  
                min=edge[j].lowcost;
                min_point=j;
            }
        }
        // 找到之后将点的根节点更新
        VType root1 = Find(VexSet, edge[min_point].Head);
        VType root2 = Find(VexSet, edge[min_point].Tail);
        VexSet[root1] = root2;
        sum += min;
        printf("选中边 (%d , %d) 权值：%d\n", edge[min_point].Head, edge[min_point].Tail, min);
    }
    printf("总权值为%d",sum);
}

//Dijkstra算法遍历
void Dijkstra(AMGraph *G,VType v0){
    //需要3个辅助数组  path 记录前驱节点，方便后续遍历  dist 记录最短距离  s  记录是否找到最短路径
    int Path[7];
    int S[7];
    int dist[7];
    int v=Locate(G,v0);
    //对数组做初始化
    for (int i = 0; i < G->vexnum; i++)
    {
        S[i]=0; //都未纳入
        dist[i] = G->arcs[v][i]; // 将初始距离写入
        if (dist[i]!=MaxINT)
        {
            Path[i] = v; // 有边则有前驱
        }else{
            Path[i]=-1;
        }
    }
    S[v]=1; //将顶点纳入
    dist[v]=0;
    Path[v]=-1;
    //开始选点  还有n-1个点未选
    for (int i = 1; i < G->vexnum; i++)
    {
        //找距离不为零但是dist最小的
        int min=MaxINT;
        int min_point=-1;
        for (int j = 0; j < G->vexnum; j++)
        {
            if (S[j]==0&&dist[j]<min)
            {
                min = dist[j];
                min_point=j;
            }
        }
        if(min_point == -1) break; //剩下点全部不可达，直接退出循环
        //找到后将点纳入集合，更新各数组
        S[min_point]=1;
        //松弛
        for (int k = 0; k < G->vexnum; k++)
        {
            //更新不在集合且dist会更小的点
            if (S[k]==0&&G->arcs[min_point][k]!=MaxINT)
            {
                //经过该点过另一点的距离比原来的距离要短
                if (G->arcs[min_point][k]+min<dist[k])
                {
                    dist[k]=G->arcs[min_point][k]+min;
                    Path[k]=min_point;  
                }
            }
        }
    }
    //查找完毕，输出结果
    for (int i = 0; i < G->vexnum; i++)
    {
        if(i == v) continue;   // 跳过起点到自己
        //不可达直接打印
        if (dist[i] == MaxINT)
        {
            printf("%d -> %d 不可达\n", G->vexs[v], G->vexs[i]);
            continue;
        }
        printf("%d 到 %d 的最短距离=%d 路径 ", v0, G->vexs[i],dist[i]);
        //用栈来存数据后面打印
        int k=i;
        stack S=StackInit();
        Push(S,k); // 先把终点i压进去
        int cnt=1;
        while (Path[k]!=-1)
        {
            k = Path[k];
            Push(S,k);
            cnt++;
        }
        for (int j = cnt-1; j >= 0; j--)
        {
            printf("%d",G->vexs[Pop(S)]);
            if (j!=0)
            {
                printf("->");
            }
        }
        printf("\n");
    }    
}

// Floyd算法遍历
// 递归遍历Floyd
void PrintFloyd(int Path[7][7], int begin, int end)
{
    // 找到头就打印
    if (Path[begin][end] == -1)
    {
        if (begin == end)
        {
            printf("%d", begin);
        }
        else
        {
            printf("不可达\n");
        }
        return;
    }
    // 还没有就继续递归
    PrintFloyd(Path, begin, Path[begin][end]);
    printf("->%d",end);
}

void Floyd(AMGraph *G,int D[7][7],int Path[7][7]){
    //用到两个辅助数组  D[i][j] i到j的最短距离  Path[i][j] i到j最短距离的前驱
    //初始化两个辅助数组
    for (int i = 0; i < G->vexnum; i++)
    {
        for (int j = 0; j < G->vexnum; j++)
        {
            if (i==j)
            {
                D[i][j]=0;
            }
            else{
            D[i][j]=G->arcs[i][j];   
            }   
            if (G->arcs[i][j]!=MaxINT)
            {
                Path[i][j]=i;
            }else{
                Path[i][j]=-1;
            }
        }
        Path[i][i]=-1;
    }
    //初始化完成后 做三次循环，分别找i过k到j的min
    for (int k = 0; k < G->vexnum; k++)
    {
        for (int i = 0; i < G->vexnum; i++)
        {
            for (int j = 0; j < G->vexnum; j++)
            {
                //核心公式 D[i][j]=min(D[i][j],D[i][k]+D[k][j])
                if (D[i][k]!=MaxINT&&D[k][j]!=MaxINT&&D[i][j]>D[i][k]+D[k][j])
                {
                    //过k到j的长度比原来的小则更新
                    D[i][j]=D[i][k]+D[k][j];
                    Path[i][j]=Path[k][j];
                }
            }
        }
    }
    //更新完开始遍历
    for (int i = 0; i < G->vexnum; i++)
    {
        for (int j = 0; j < G->vexnum; j++)
        {
            if (i == j) continue;
            printf("v%d -> v%d 最短长度：%d ，路径：", i, j, D[i][j]);
            PrintFloyd(Path,i,j);
            printf("\n");
        }
    }
}
int main()
{
    AMGraph *G=CreateAMGraph();
    printf("输出邻接矩阵\n");
    Traverse(G);
    printf("\n邻接矩阵 DFS遍历\n");
    int visited_DFS[7]={0};
    DFS(G,0,visited_DFS);
    printf("\n邻接矩阵 BFS遍历\n");
    int visited_BFS[7]={0};
    BFS(G,0,visited_BFS);
    printf("\n邻接矩阵 Prim生成最小生成树\n");
    Prim(G,0);
    printf("\n邻接矩阵 Kruskal生成最小生成树\n");
    Kruskal(G);
    printf("\n邻接矩阵 Dijkstra找最短路径\n");
    Dijkstra(G,0);
    printf("\n邻接矩阵 Floyd算法找多源最短路径\n");
    int D[7][7];
    int Path[7][7];
    Floyd(G,D,Path);
    return 0;
}
