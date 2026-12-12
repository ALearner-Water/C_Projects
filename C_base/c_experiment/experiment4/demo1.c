#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 掷两个骰子，返回和
int rollDice()
{
    int d1 = rand() % 6 + 1;
    int d2 = rand() % 6 + 1;
    printf("骰子点数为%d和%d 和为%d\n", d1, d2, d1 + d2);
    return d1 + d2;
}

int main(void)
{
    srand((unsigned)time(NULL));

    int sum = rollDice();

    if (sum == 7 || sum == 11)
    {
        printf("第一次点数和为 %d，游戏者获胜\n", sum);
        return 0;
    }
    else if (sum == 2 || sum == 3 || sum == 12)
    {
        printf("第一次点数和为 %d，游戏者输\n", sum);
        return 0;
    }

    // 剩下情况：记下目标点数，最多再投 7 次
    int point = sum;
    int win = 0;
    for (int i = 1; i <= 7; i++)
    {
        int cur = rollDice();
        if (cur == point)
        {
            printf("第 %d 次投掷，得到目标 %d，游戏者获胜\n", i, point);
            win = 1;
            break;
        }
    }
    if (!win)
    {
        printf("已经投掷 7 次仍未得到目标 %d，游戏者输\n", point);
    }
    return 0;
}
