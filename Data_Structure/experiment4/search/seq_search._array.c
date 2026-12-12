#include <stdio.h>
#include <stdlib.h>
#include <time.h>
typedef char ElType;

//生成随机不重复数
void Ran_Num(char c[],int n){
    int label[26]={0};
    int i=0;
    srand((unsigned)time(NULL));
    while (i!=(n-1))
    {
        char r=rand()%26+'a';
        int label_number=r-'a';
        if (label[label_number]==0)
        {
            label[label_number]=1;
            c[i++]=r;
        }
    }
}

//遍历
void Traverse(ElType c[],int len){
    for (int i = 0; i < len-1; i++)
    {
        printf("%c ",c[i]);
    }
}

    // 顺序查找 数组
int Sequential_Search_Array(ElType c[], int len, ElType letter)

{   //最后一个当哨兵  返回17就是没找到
    c[len]=letter;
    int i=0;
    while (c[i]!=c[len])
    {
        i++;
    }
    return i;
}

int main(){
    // 生成16个不重复的字母（a-z）  有哨兵，最后一个当哨兵
    char c[17] = {0};
    Ran_Num(c, 17);
    int len = sizeof(c) / sizeof(c[0]);
    char letter;
    printf("使用数组\n");
    Traverse(c, len);

    // 查找

    printf("\n请输入要查找的字母\n");
    scanf("%c", &letter);
    int index = Sequential_Search_Array(c, len, letter);
    if (index == 17)
    {
        printf("未找到\n");
    }
    else
    {
        printf(" %c 在第%d个", letter, index);
    }  
    return 0;
}