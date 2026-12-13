#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct TNode
{
    char data;
    struct TNode *LChild;
    struct TNode *RChild;
}TNode,*Tree;

//生成不重复字母
void Create_Letter(char arr[]){
    int label[26]={0};
    int i=0;
    while(i<16)
    {
        char letter=rand()%26+97;
        if (label[letter-97]==0)
        {
            arr[i]=letter;
            label[letter-97]=1;
            i++;
        }
    }
}

//遍历
void Traverse(char arr[],int n){
    for (int i = 0; i < n; i++)
    {
        printf("%c ",arr[i]);
    }  
}

//递归先序
void Pre_Order(Tree T){
    if (T!=NULL)
    {
        printf("%c ",T->data);
        Pre_Order(T->LChild);
        Pre_Order(T->RChild);
    }
}
//递归中序
void In_Order(Tree T)
{
    if (T != NULL)
    {
        In_Order(T->LChild);
        printf("%c ", T->data);
        In_Order(T->RChild);
    }
}

//插入节点
void Insert(Tree *T,char data){
    //为空可以插入
    if (*T==NULL)
    {
        TNode *node=(TNode*)malloc(sizeof(TNode));
        node->data=data;
        node->LChild=node->RChild=NULL;
        //创建好节点之后还需要接上树
        *T=node;
    }else{
        //不断递归找到叶子插入
        if ((*T)->data>=data)
        {
            Insert(&(*T)->LChild,data);
        }
        else{
            Insert(&(*T)->RChild,data);
        }
    }
}

//删除节点
void Delete(Tree *T){

}
//BST查找
int BST_Search(Tree T,char search,int *compare){
    while (T!=NULL)
    {
        (*compare)++;
        if (T->data == search)
        {
            return 1;
        }else if (T->data>=search)
        {
           return BST_Search(T->LChild,search,compare);
        }else{
            return BST_Search(T->RChild,search,compare);
        }
    }
    return -1;
}

int main(){
    srand((unsigned)time(NULL));
    char arr[16];
    Create_Letter(arr);
    Traverse(arr,16);
    Tree T=NULL;
    //插入节点
    for (int i = 0; i < 16; i++)
    {
        Insert(&T,arr[i]);
    }
    //遍历输出
    printf("\n先序遍历\n");
    Pre_Order(T);
    printf("\n中序遍历\n");
    In_Order(T);
    //查找
    printf("\n请输入查找字母\n");
    char letter;
    int compare=0;
    scanf("%c",&letter);
    int index=BST_Search(T,letter,&compare);
    if (index==-1)
    {
        printf("查找失败,查找次数为%d次",compare);
    }else{
        printf("查找成功,查找次数为%d",compare);
    }
    return 0;
}

