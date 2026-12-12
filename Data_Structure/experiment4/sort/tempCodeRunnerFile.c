    printf("快速排序\n");
    int quick_compare = 0;
    int quick_move = 0;
    int quick_arr[16];
    memcpy(quick_arr, arr, sizeof(arr));
    QuickSort(quick_arr,0,16,&quick_compare, &quick_move,16);
    printf("比较次数为；%d,移动次数为；%d\n\n",quick_compare, quick_move);