#include <stdio.h>
#include <stdlib.h>
#include <time.h>
typedef char ElType;

typedef struct link_list
{
    ElType data;
    struct link_list *next;
}node,*link_list;

//init
link_list Init(){
    link_list L=(link_list)malloc(sizeof(node));
    if (L == NULL)
    {
        return NULL;
    }
    L->data = 0;
    L->next = NULL;
    return L;
}

//生成节点
node* Create_Node(ElType e){
    node *Node=(node*)malloc(sizeof(node));
    if (Node == NULL)
    {
        return NULL;
    }
    Node->data=e;
    Node->next=NULL;
    return Node;
}

//头插
void Insert(link_list L,ElType e){
    node *Node=Create_Node(e);
    Node->next=L->next;
    L->next=Node;
}

// 生成随机不重复数
void Ran_Num(link_list L,int n)
{
    int label[26]={0};  //还是需要辅助数组
    int i=0;
    while (i!=n)
    {
        ElType r=rand()%26+'a';
        int label_num=r-'a';
        if (label[label_num]!=1)
        {
            label[label_num]=1;
            Insert(L,r);
            i++;
        } 
    }
}

//遍历
void Traverse(link_list L){
    link_list p=L->next;
    while (p!=NULL)
    {
        printf("%c ",p->data);
        p=p->next;
    }
}

int Sequential_Search_Link_List(link_list L,ElType e){
    link_list p=L->next;
    int i=0;
    while (p!=NULL)
    {
        if (p->data==e)
        {
            return i;
        }
    }
    return -1;
}

int main(){
    // 生成随机数
    srand((unsigned)time(NULL));
    link_list L = Init();
    Ran_Num(L, 16);
    printf("使用链表\n");
    Traverse(L);
    // 查找
    ElType letter;
    printf("\n请输入要查找的字母\n");
    scanf("%c", &letter);
    int index = Sequential_Search_Link_List(L, letter);
    if (index == -1)
    {
        printf("未找到");
    }
    else
    {
        printf(" %c 在第%d个", letter, index);
    }
}