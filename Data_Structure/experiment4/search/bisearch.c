#include <stdio.h>
#include <stdlib.h>
#include <time.h>
typedef int ElType;

//生成随机数
void Ran_Num(ElType array[],int len){
    for (int i = 0; i < len; i++)
    {
        int r = rand() % 90 + 10;
        array[i]=r;
    }
}

//排序 冒泡
void sort(ElType array[],int len){
    for (int i = 0; i < len-1; i++)
    {
        for (int j = 0; j < len-1-i; j++)
        {
            if (array[j]>array[j+1])
            {
                ElType temp=array[j];
                array[j]=array[j+1];
                array[j+1]=temp;
            }
        }
    }
}

void Traverse(ElType array[],int len){
    for (int i = 0; i < len; i++)
    {
        printf("%d ",array[i]);
    }
}

//折半查找
int Bisearch(ElType arr[],int len,ElType search,int *cnt){
    int low=0;
    int high=len-1;
    while (low<=high)
    {
        int mid = (low + high) / 2;
        if (arr[mid]==search)
        {
            (*cnt)++;
            return mid;
        }else if (arr[mid]<search)  //search在mid右边
        {
            (*cnt)++;
            low=mid+1;
        }else if (arr[mid]>search)
        {
            (*cnt)++;
            high=mid-1;
        }
    }
    return -1;
}

int main(){
    //生成随机数
    srand((unsigned)time(NULL));
    int n=10;
    ElType arr[10]={0};
    Ran_Num(arr,n);
    sort(arr,n);
    printf("折半查找\n");
    Traverse(arr,n);

    //查找
    printf("\n请输入查找数字\n");
    ElType search;
    int len=sizeof(arr)/sizeof(arr[0]);
    scanf("%d", &search);
    int cnt=0;
    int index=Bisearch(arr,len,search,&cnt);
    if (index==-1)
    {
        printf("数字不在数组里面  查找次数：%d\n",cnt);
    }else{
        printf("%d在第%d个  查找次数：%d",search,index,cnt);
    }
    
}