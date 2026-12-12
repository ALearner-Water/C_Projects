#include <stdio.h>
#include <stdlib.h>
typedef int VType; // 顶点数据类型
#define MaxINT 0x3f3f3f3f // 无穷远

//队列
typedef struct Node
{
    VType data;
    struct Node *next;
}Node;

typedef struct queue
{
    Node *front;
    Node *rear;
}queue;

//初始化
queue *QueueInit(){
    queue *Q=(queue*)malloc(sizeof(queue));
    Node *node=(Node*)malloc(sizeof(Node));
    node->next=NULL;
    Q->front=Q->rear=node;
    return Q;
}
//入队
void InQueue(queue *Q,VType e){
    Node *node=(Node*)malloc(sizeof(Node));
    node->data=e;
    node->next=NULL;
    Q->rear->next=node;
    Q->rear=node;
}
//出队
VType DeQueue(queue *Q){
    Node *node=Q->front->next;
    VType v=node->data;
    Q->front->next=node->next;
    if (Q->rear == node)
    {
        Q->rear = Q->front;
    }
    free(node);
    return v;
}

//栈
typedef struct stack
{
    VType data;
    struct stack *next;
}node,*stack;

//初始化
stack StackInit(){
    stack S=(node*)malloc(sizeof(node));
    S->next=NULL;
    return S;
}
//入栈
void Push(stack S,VType e){
    node *q=(node*)malloc(sizeof(node));
    q->data=e;
    q->next=S->next;
    S->next=q;
}
//出栈
VType Pop(stack S){
    node *q=S->next;
    VType v=q->data;
    S->next=q->next;
    free(q);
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
        G->adjlist[i].data = i;        // 顶点的值就是编号i
        G->adjlist[i].first = NULL; // 一开始，每个顶点还没有边，链表为空
    }
    // 添加边
    addArc(G, 0, 1, 28);
    addArc(G, 1, 0, 28);
    addArc(G, 0, 5, 10);
    addArc(G, 5, 0, 10);
    addArc(G, 1, 2, 16);
    addArc(G, 2, 1, 16);
    addArc(G, 1, 6, 14);
    addArc(G, 6, 1, 14);
    addArc(G, 2, 3, 12);
    addArc(G, 3, 2, 12);
    addArc(G, 3, 4, 22);
    addArc(G, 4, 3, 22);
    addArc(G, 3, 6, 18);
    addArc(G, 6, 3, 18);
    addArc(G, 4, 5, 25);
    addArc(G, 5, 4, 25);
    addArc(G, 4, 6, 24);
    addArc(G, 6, 4, 24);
    return G;
}
//遍历输出
void Traverse(ALGraph *G){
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

//DFS遍历  连通图
void DFS(ALGraph *G,int v,int visited[]){
    printf("%d ",G->adjlist[v].data);   //输出取出的顶点
    visited[v]=1;       //输出后标记1
    ArcNode *p=G->adjlist[v].first;     //指向下一个节点
    while (p!=NULL){
        if (visited[p->adjvex]!=1)     //没被标记就继续递归
        {
            DFS(G,p->adjvex,visited);
        }
        p=p->next;      //被标记就继续找下一个邻接点
    }
}

//通用DFS遍历
void DFSTraverse(ALGraph *G,int v){
    int visited[7]={0};
    for (int i = 0; i < G->vexnum; i++)     //如果被标记就看下一个顶点
    {
        if (visited[i]!=1)          //找到连通分量
        {
            DFS(G,v,visited);       //对该连通分量DFS
        }
    }
}

//BFS遍历
void BFS(ALGraph *G,int v,int visited[]){
    //构建队列来处理邻接点
    queue *Q=QueueInit();
    //打印头顶点并入队
    printf("%d ",G->adjlist[v].data);
    visited[v]=1;
    InQueue(Q,v);
    //队非空就还有顶点没遍历
    while (Q->front!=Q->rear)
    {
        //出队然后找邻接点将邻接点入队
        VType cur=DeQueue(Q);
        ArcNode *p=G->adjlist[cur].first;   //拿到表头
        while (p!=NULL)
        {
            if (visited[p->adjvex]!=1)
            {
                printf("%d ",G->adjlist[p->adjvex].data);
                visited[p->adjvex]=1;
                InQueue(Q,p->adjvex);
            }
            p=p->next;
        }      
    }   
}

// BFS通用遍历
void BFSTraverse(ALGraph* G){
    int visited[7]={0};
    for (int i = 0; i < G->vexnum; i++)
    {
        if (visited[i]!=1)
        {
            BFS(G,i,visited);
        }
    }
}

//Prim算法
int Locate(ALGraph *G,VType v0){
    for (int i = 0; i < G->vexnum; i++)
    {
        if (v0==G->adjlist[i].data)
        {
            return i;
        }
    }
    return -1;
}
void Prim(ALGraph *G,VType v0){
    int sum=0;
    //先构造辅助数组
    struct 
    {
        VType v;    //顶点与集合最近的点
        int lowcost;    //最小权
    }closedge[100]; //顶点到集合的最小边
    //初始化closedge
    int point=Locate(G,v0);
    for (int i = 0; i < G->vexnum; i++)
    {
        closedge[i].lowcost=MaxINT;
        closedge[i].v=G->adjlist[point].data;
    }
    ArcNode *node = G->adjlist[point].first;
    while (node != NULL)
    {
        closedge[node->adjvex].lowcost = node->weigth;
        closedge[node->adjvex].v= v0;
        node = node->next;
    }
    //将v0放入集合
    closedge[point].lowcost=0;
    //开始找最小值  n个顶点有n-1条边
    for (int i = 1; i < G->vexnum; i++)
    {
        int min = MaxINT;
        int min_point = -1;
        //找最小值
        for (int j = 0; j < G->vexnum; j++)
        {
            if (closedge[j].lowcost!=0&&closedge[j].lowcost<min)
            {
                min=closedge[j].lowcost;
                min_point=j;
            }
        }
        //找到之后打印然后将点加入集合
        printf("%d -- %d  %d\n",closedge[min_point].v,G->adjlist[min_point].data,min);
        sum+=closedge[min_point].lowcost;
        closedge[min_point].lowcost=0;
        //更新closedge数组
        node=G->adjlist[min_point].first;
        while (node!=NULL)
        {
            //邻接点还无加入集合且权比现在的大
            if (closedge[node->adjvex].lowcost!=0&&closedge[node->adjvex].lowcost > node->weigth)
            {
                closedge[node->adjvex].v=G->adjlist[min_point].data;
                closedge[node->adjvex].lowcost=node->weigth;
            }
            node=node->next;
        }   
    }
    printf("最小生成树总权值 = %d\n", sum);
}

//Kruskal算法  只是提取边的代码不一样其他完全一样
typedef struct 
{
    VType Head;
    VType Tail;
    int lowcost;
}Edge;

//找根节点
VType Find(VType VexSet[],VType v0){
    if (VexSet[v0]!=v0)
    {
        VexSet[v0]=Find(VexSet,VexSet[v0]);
    }
    return VexSet[v0];
}
void Kruskal(ALGraph *G){
    Edge edge[9];
    VType VexSet[7];
    int edge_point=0;
    int sum=0;
    //开始初始化
    for (int i = 0; i < G->vexnum; i++)
    {
        //这里不一样 邻接表会存两次边 我们只需要小到大的那一条
        ArcNode *node=G->adjlist[i].first;
        while (node!=NULL)
        {
            if (i<node->adjvex)
            {
                edge[edge_point].Head=G->adjlist[i].data;
                edge[edge_point].Tail=G->adjlist[node->adjvex].data;
                edge[edge_point].lowcost=node->weigth;
                edge_point++;
            }
            node=node->next;
        }
        VexSet[i]=i;
    }
    //n-1条边
    for (int i = 1; i < G->vexnum; i++)
    {
        //找最小的边
        int min=MaxINT;
        int min_point=-1;
        for (int j = 0; j <edge_point; j++)
        {
            if (Find(VexSet,edge[j].Head)!=Find(VexSet,edge[j].Tail))   //根节点不一样
            {
                if (min>edge[j].lowcost)
                {
                    min=edge[j].lowcost;
                    min_point=j;
                }
            }
        }
        //找到之后输出打印然后更新根节点
        sum+=min;
        VType root1=Find(VexSet,edge[min_point].Head);
        VType root2=Find(VexSet,edge[min_point].Tail);
        VexSet[root1]=root2;
        printf("选中边 (%d , %d) 权值：%d\n", edge[min_point].Head, edge[min_point].Tail, min);
    }
    printf("总权值为%d",sum);
}

//Dijkstra遍历
void Dijkstra(ALGraph *G,VType v0){
    //跟邻接矩阵一样只是初始化不一样 需要三个辅助数组
    int Path[7];
    int S[7]={0};
    int dist[7];
    int v=Locate(G,v0);
    //初始化
    for (int i = 0; i < G->vexnum; i++)
    {
        dist[i] = MaxINT;
        Path[i]=-1;
    }
    ArcNode *node = G->adjlist[v].first;
    while (node!=NULL)
    {
        dist[node->adjvex]=node->weigth;
        Path[node->adjvex]=v;
        node=node->next;
    }
    //将源点放入集合
    Path[v]=-1;
    dist[v]=0;
    S[v]=1;
    //还要找n-1个点
    for (int i = 1; i < G->vexnum; i++)
    {
        //找最小值
        int min=MaxINT;
        int min_point=-1;
        for (int j = 0; j < G->vexnum; j++)
        {
            if (S[j]==0&&dist[j]<min)
            {
                min=dist[j];
                min_point=j;
            }
        }
        if(min_point == -1) break;
        // 找到之后纳入集合
        S[min_point]=1;
        //更新数组
        ArcNode *node=G->adjlist[min_point].first;
        while (node!=NULL)
        {
            if (S[node->adjvex]==0&&dist[min_point] + (node->weigth) < dist[node->adjvex])
            {
                dist[node->adjvex] = dist[min_point] + (node->weigth);
                Path[node->adjvex] = min_point;
            }
            node=node->next;
        }
    }
    //用栈来遍历
    for (int i = 0; i < G->vexnum; i++)
    {
        if (i == v)
            continue;
        if (dist[i] == MaxINT)
        {
            printf("%d -> %d 不可达\n", v0, G->adjlist[i].data);
            continue;
        }
        printf("%d 到 %d 的最短距离=%d 路径 ", v0, G->adjlist[i].data, dist[i]);
        int k =i;
        stack S=StackInit();
        //先压入终点
        Push(S,k);
        int cnt=1;
        while (Path[k]!=-1)
        {
            k=Path[k];
            Push(S,k);
            cnt++;
        }
        //开始反向遍历
        for (int j = cnt-1; j >=0 ; j--)
        {
            printf("%d",Pop(S));
            if (j!=0)
            {
                printf("->");
            }
        }
        printf("\n");
    }
}

int main()
{
    ALGraph *G=CreateALGraph();
    printf("输出邻接表\n");
    Traverse(G);
    printf("\n邻接表 DFS遍历\n");
    DFSTraverse(G,0);
    printf("\n邻接表 BFS遍历\n");
    BFSTraverse(G);
    printf("\n邻接表 Prim算法生成最小生成树\n");
    Prim(G,0);
    printf("\n邻接表 Kruskal算法生成最小生成树\n");
    Kruskal(G);
    printf("\n邻接表 Dijkstra找最短路径\n");
    Dijkstra(G, 0);
    return 0;
}