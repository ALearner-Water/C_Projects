#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

//生成随机数
void Ran_Num(int arr[],int n){
    for (int i = 0; i < n; i++)
    {
        int ran=rand()%90+10;
        arr[i]=ran;
    }
}

//输出中间结果
void Traverse(int array[], int len)
{
    for (int i = 0; i < len; i++)
    {
        printf("%d ", array[i]);
    }
    printf("\n");
}

//冒泡排序
void Bubble(int arr[], int n, int *compare, int *move)
{
    for (int i = 0; i < n-1; i++)
    {
        int swap = 0;
        for (int j = 0; j < n-1-i; j++)
        {
            (*compare)++;
           if (arr[j]>arr[j+1])
           {
            int temp=arr[j+1];
            arr[j+1]=arr[j];
            arr[j]=temp;
            (*move)++;
            swap=1;
           }
        }
        // printf("冒泡中间结果\n");
        // Traverse(arr, n);
        if (swap==0)
        {
            break;
        }
        
    }
}

//双向冒泡  两个指针同时往中间走，一趟向左一趟向右 有序就提前退出
void CocktailSort(int arr[],int n,int *compare,int *move){
    int swap=0; //是否交换 无交换则退出
    int low=0;
    int high=n-1;
    while (high>low)
    {   
        //一趟向右
        for (int i = 0; i < high; i++)
        {
            (*compare)++;
            if (arr[i]>arr[i+1])
            {
                int temp=arr[i+1];
                arr[i+1]=arr[i];
                arr[i]=temp;
                (*move)++;
                swap=1;
            }
        }
        high--;    //排好一个
        if (swap==0)
        {
            break;
        }
        //一趟向左
        swap=0; //重置
        for (int k = high; k > low; k--)
        {
            (*compare)++;
            if (arr[k-1] > arr [k])
            {
                int temp = arr[k-1];
                arr[k-1] = arr[k];
                arr[k] = temp;
                (*move)++;
                swap = 1;
            }
        }
        low++;  //排好一个
        if (swap == 0)
        {
            break;
        }
        // printf("双向冒泡中间结果\n");
        // Traverse(arr, n);
    }
}

//直接插入排序
void Insert_Sort(int arr[], int n, int *compare, int *move)
{
    for (int i = 1; i < n; i++)
    {
        int temp = arr[i];
        int j=0;
        for (j = i; j > 0; j--)
        {
            (*compare)++;
            if (arr[j - 1] > temp)
            {
                arr[j] = arr[j - 1];    //比大小然后移空位
                (*move)++;
            }
            else
            {
                break;
            }
        }
        arr[j] = temp;
        // printf("直接插入中间结果\n");
        // Traverse(arr, n);
    }
}

//折半插入排序
void Binary_InsertSort(int arr[], int n, int *compare, int *move){
    //通过折半查找找到要插入的位置然后再用直接插入的方法插入数据
    for (int i = 1; i < n; i++)
    {
        int temp=arr[i];
        int low=0;
        int high=i-1;
        while (low<=high)
        {
            int mid=(low+high)/2;
            (*compare)++;
            if (arr[mid]>temp)
            {
                high=mid-1;
            }else if (arr[mid]<=temp)   //保证稳定排序
            {
                low=mid+1;
            }            
        }
        int j=0;
        for (j =i; j >low; j--)
        {
            arr[j]=arr[j-1];
            (*move)++;
        }
        arr[j]=temp;    //将空位插入
        // printf("折半插入中间结果\n");
        // Traverse(arr, n);
    }
    
}

//选择排序
void SelectSort(int arr[], int n, int *compare, int *move){
    //每一趟都选最小的然后放到前面
    for (int i = 0; i < n-1; i++)
    {
        //假设i为min
        int min_point=i;
        int j = 0;
        for ( j = i; j < n; j++)
        {
            (*compare)++;
            if (arr[j]<arr[min_point])
            {
                min_point=j;
            }
        }
        //找到之后交换
        if (min_point==i)
        {
            //i就是最小的不需要交换
            continue;
        }
        else{
            int temp=arr[min_point];
            arr[min_point]=arr[i];
            arr[i]=temp;
            (*move)++;
        }
        // printf("选择排序中间结果\n");
        // Traverse(arr, n);
    }
}

//快速排序
//先找到基准值所要放的下标
int Partition(int arr[], int low, int high, int *compare, int *move){
    //设定基准值，后从左往右找大于基准放右边  先从右往左找小于基准放左边
    int pivot=arr[low];
    int i=low;
    int j=high;
    while (i<j)
    {
        //先找小于基准的放到左边
        while (i<j&&arr[j]>=pivot)
        {
            (*compare)++;
            j--;
        }
        if (i<j)
        {
            arr[i] = arr[j];
            (*move)++;
            i++;
        }
        //再找大于基准的放右边
        while (i<j&&arr[i]<pivot)
        {
            (*compare)++;
            i++;
        }
        if (i<j)
        {        
            arr[j] = arr[i];
            (*move)++;
            j--;
        }
    }
    //low就是pivot要插入的
    arr[i]=pivot;
    (*move)++;
    return i;   //这个就是基准值下标 继续递归两边
}
void QuickSort(int arr[], int low, int high, int *compare, int *move,int n){
    if (low<high)
    {
        // 找到基准值
        int pos = Partition(arr, low, high, compare, move);
        //继续递归左右半边
        // printf("快速排序中间结果\n");
        // Traverse(arr, n);
        QuickSort(arr,low,pos-1,compare,move,n);
        QuickSort(arr,pos+1,high,compare,move,n);
    }   
}

//二路归并排序
//从一个数开始慢慢合并
void Merge(int arr[],int low,int high,int *compare,int*move){
    //需要将low-mid and mid+1-high合并 使用辅助数组最后再一起复制回去
    int i=low;
    int mid=(low+high)/2;
    int j=mid+1;
    int index=i;
    int temp[100]={0};
    //比大小，小的放进去
    while (i<=mid&&j<=high)
    {
        (*compare)++;
        if (arr[j]>arr[i])
        {
            temp[index++]=arr[i++];
        }
        else
        {
            temp[index++]=arr[j++];
        }
    }
    //剩下的直接复制
    while (i<=mid)
    {
        temp[index++]=arr[i++];
    }
    while (j<=high)
    {
        temp[index++]=arr[j++];
    }
    //再全部copy
    for (int p = low; p <= high; p++)
    {
        arr[p] = temp[p];
        (*move)++;
    }
}
void MergeSort(int arr[],int low,int high,int n,int *compare,int *move){
    if (low<high)
    {
        //不断折半
        int mid=(low+high)/2;
        MergeSort(arr,low,mid,n,compare,move);
        MergeSort(arr,mid+1,high,n,compare,move);
        // 没得折了就合并
        Merge(arr, low, high, compare, move);
        // printf("二路归并排序中间结果\n");
        // Traverse(arr, n);
    }
}

//堆排序
//堆调整
void HeapIfy(int arr[],int size,int node,int *compare,int *move){
    //找到节点的左右孩子
    int max=node;
    int j=2*node+1; //节点左孩子
    int k=2*node+2; //节点右孩子
    //找最大的点，然后再交换    不能动已经是堆的
    (*compare)++;
    if (j<size&&arr[j]>arr[max])
    {
        max=j;
    }
    (*compare)++;
    if (k<size&&arr[k]>arr[max])
    {
        max=k;
    }
    if (max!=node)
    {
        int temp=arr[max];
        arr[max]=arr[node];
        arr[node]=temp;
        (*move)++;
        //继续下沉
        HeapIfy(arr, size, max,compare,move);
    }
}
void HeapSort(int arr[],int n,int *conpare,int *move){
    //建堆 从最后一个非孩子节点开始找
    for (int i = n/2-1; i >=0; i--)
    {
        HeapIfy(arr,n,i,conpare,move);
    }
    //将根节点换到最后然后继续调整
    for (int j = n - 1; j > 0; j--)
    {
        // 堆顶和当前堆最后一个交换
        int t = arr[0];
        arr[0] = arr[j];
        arr[j] = t;
        // 堆现在只有j个元素，修复堆顶
        HeapIfy(arr, j, 0,conpare,move);
    }
}

int main()
{
    srand((unsigned)time(NULL));
    int arr[16] = {0};
    Ran_Num(arr, 16);
    printf("初始序列\n");
    Traverse(arr, 16);

    // 冒泡
    printf("冒泡排序\n");
    int bubble_compare = 0;
    int bubble_move = 0;
    int bubble_arr[16];
    memcpy(bubble_arr, arr, sizeof(arr)); // 复制一份数组
    Bubble(bubble_arr, 16, &bubble_compare, &bubble_move);
    printf("比较次数为；%d,移动次数为；%d\n\n", bubble_compare, bubble_move);

    // 直接插入排序
    printf("直接插入排序\n");
    int insert_compare = 0;
    int insert_move = 0;
    int insert_arr[16];
    memcpy(insert_arr, arr, sizeof(arr));
    Insert_Sort(insert_arr, 16, &insert_compare, &insert_move);
    printf("比较次数为；%d,移动次数为；%d\n\n", insert_compare, insert_move);

    // 折半插入排序
    printf("折半插入排序\n");
    int b_insert_compare = 0;
    int b_insert_move = 0;
    int b_inaert_arr[16];
    memcpy(b_inaert_arr, arr, sizeof(arr));
    Binary_InsertSort(b_inaert_arr, 16, &b_insert_compare, &b_insert_move);
    printf("比较次数为；%d,移动次数为；%d\n\n", b_insert_compare, b_insert_move);

    // 双向冒泡排序
    printf("双向冒泡排序\n");
    int cocktail_compare = 0;
    int cocktail_move = 0;
    int cocktail_arr[16];
    memcpy(cocktail_arr, arr, sizeof(arr));
    CocktailSort(cocktail_arr, 16, &cocktail_compare, &cocktail_move);
    printf("比较次数为；%d,移动次数为；%d\n\n", cocktail_compare, cocktail_move);

    // 选择排序
    printf("选择排序\n");
    int select_compare = 0;
    int select_move = 0;
    int select_arr[16];
    memcpy(select_arr, arr, sizeof(arr));
    SelectSort(select_arr, 16, &select_compare, &select_move);
    printf("比较次数为；%d,移动次数为；%d\n\n", select_compare, select_move);

    // 快速排序
    printf("快速排序\n");
    int quick_compare = 0;
    int quick_move = 0;
    int quick_arr[16];
    memcpy(quick_arr, arr, sizeof(arr));
    QuickSort(quick_arr, 0, 16, &quick_compare, &quick_move, 16);
    printf("比较次数为；%d,移动次数为；%d\n\n", quick_compare, quick_move);

    // 二路归并排序
    printf("二路归并排序\n");
    int merge_compare = 0;
    int merge_move = 0;
    int merge_arr[16];
    memcpy(merge_arr, arr, sizeof(arr));
    MergeSort(merge_arr, 0, 16, 16, &merge_compare, &merge_move);
    printf("比较次数为；%d,移动次数为；%d\n\n", merge_compare, merge_move);

    // 堆排序
    printf("堆排序\n");
    int heap_compare = 0;
    int heap_move = 0;
    int heap_arr[16];
    memcpy(heap_arr, arr, sizeof(arr));
    HeapSort(heap_arr,16, &heap_compare, &heap_move);
    printf("比较次数为；%d,移动次数为；%d\n\n", heap_compare, heap_move);
}