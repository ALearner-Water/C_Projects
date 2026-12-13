#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//表长选24 p选最大质数23  有16个关键字
void Hash_Insert(int arr[],int key){
    int p=23;
    int m=24;
    //插入的原本下标
    int index=key%p;
    //出现冲突，用线性探测法处理
    if (arr[index]!=0)
    {
        int d=1;
        int new_index=(index+d)%m;
        while (arr[new_index]!=0)
        {
            new_index=(index+(++d))%m;
        }
        arr[new_index]=key;
    }else{
    arr[index]=key;     //没有冲突直接赋值
    }
}

//哈希查找
int Hash_Search(int arr[],int search,int *compare){
    int p=23;
    int m=24;
    int index=search%p; //找到关键字下标
    int d=1;
    (*compare)++;
    if (arr[index] == search)
    {
        return index;
    }
    if (arr[index] == 0)
    {
        return -1;
    }
    else{
        while (1)
        {
            int new_index = (index + d) % m;
            d++;
            (*compare)++;
            if (arr[new_index]==search)
            {
                return new_index;
            }
            //找到空位就退出
            if (arr[new_index]==0)
            {
                break;
            }
        }
    }
    //查找失败返回-1
    return -1;
}

void Traverse(int array[], int len)
{
    for (int i = 0; i < len; i++)
    {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main(){
    srand((unsigned)time(NULL));
    int arr[24]={0};
    //放入随机数
    for (int i = 0; i < 16; i++)
    {
        int key=rand()%90+10;
        Hash_Insert(arr,key);
    }
    Traverse(arr,24);
    //查找
    int search=0;
    int compare=0;
    printf("请输入查找数字\n");
    scanf("%d",&search);
    int index=Hash_Search(arr,search,&compare);
    if (index==-1)
    {
        printf("查找失败,查找次数为%d",compare);
    }else
    {
        printf("查找成功,在第%d个位置,查找次数为%d",index,compare);
    }
}