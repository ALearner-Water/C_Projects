#include <stdio.h>
#include <string.h>

#define MAX_STU 50 // 最多50个学生

// 学生结构体：学号、姓名、三门成绩
typedef struct
{
    char id[20];
    char name[20];
    float c;
    float math;
    float english;
} Student;

Student stu[MAX_STU];
int count = 0; // 当前实际学生人数

// 打印全部学生信息
void printAll()
{
    for (int i = 0; i < count; i++)
    {
        printf("%s %s C:%.2f 高数:%.2f 英语:%.2f\n",
               stu[i].id, stu[i].name, stu[i].c, stu[i].math, stu[i].english);
    }
}

// 1. 添加学生
void addStudent()
{
    if (count >= MAX_STU)
    {
        printf("人数已满，无法添加！\n");
        return;
    }
    printf("输入学号 姓名 C语言 高数 英语：");
    scanf("%s %s %f %f %f", stu[count].id, stu[count].name,
          &stu[count].c, &stu[count].math, &stu[count].english);
    count++;
    printf("添加成功\n");
}

// （1）计算每个学生总分、平均分
void calcSumAvg()
{
    for (int i = 0; i < count; i++)
    {
        float sum = stu[i].c + stu[i].math + stu[i].english;
        float avg = sum / 3.0f;
        printf("%s %s 总分：%.2f 平均分：%.2f\n",
               stu[i].id, stu[i].name, sum, avg);
    }
}

// （2）计算每门课程平均分
void calcCourseAvg()
{
    if (count == 0)
    {
        printf("暂无学生数据\n");
        return;
    }
    float sumC = 0, sumM = 0, sumE = 0;
    for (int i = 0; i < count; i++)
    {
        sumC += stu[i].c;
        sumM += stu[i].math;
        sumE += stu[i].english;
    }
    printf("C语言平均分：%.2f\n", sumC / count);
    printf("高等数学平均分：%.2f\n", sumM / count);
    printf("大学英语平均分：%.2f\n", sumE / count);
}

// （3）按总分降序排序（冒泡）
void sortByTotal()
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            float s1 = stu[j].c + stu[j].math + stu[j].english;
            float s2 = stu[j + 1].c + stu[j + 1].math + stu[j + 1].english;
            if (s1 < s2)
            {
                Student temp = stu[j];
                stu[j] = stu[j + 1];
                stu[j + 1] = temp;
            }
        }
    }
    printf("按总分排序完成\n");
    printAll();
}

// （4）根据学号或者姓名查找
void searchStudent()
{
    char key[20];
    printf("输入学号/姓名查找：");
    scanf("%s", key);
    int find = 0;
    for (int i = 0; i < count; i++)
    {
        if (strcmp(stu[i].id, key) == 0 || strcmp(stu[i].name, key) == 0)
        {
            printf("找到：%s %s C:%.2f 高数:%.2f 英语:%.2f\n",
                   stu[i].id, stu[i].name, stu[i].c, stu[i].math, stu[i].english);
            find = 1;
        }
    }
    if (!find)
        printf("没有找到该学生\n");
}

// （5）按单科成绩降序排序
void sortBySingle()
{
    int choose;
    printf("选择课程：1-C语言  2-高数  3-英语：");
    scanf("%d", &choose);
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            float a, b;
            if (choose == 1)
            {
                a = stu[j].c;
                b = stu[j + 1].c;
            }
            else if (choose == 2)
            {
                a = stu[j].math;
                b = stu[j + 1].math;
            }
            else
            {
                a = stu[j].english;
                b = stu[j + 1].english;
            }
            if (a < b)
            {
                Student temp = stu[j];
                stu[j] = stu[j + 1];
                stu[j + 1] = temp;
            }
        }
    }
    printf("单科排序完成\n");
    printAll();
}

// （6）统计单科各分数段人数
void statScoreRange()
{
    int excellent = 0, good = 0, mid = 0, pass = 0, fail = 0;
    int choose;
    printf("统计哪门课：1-C  2-高数  3-英语：");
    scanf("%d", &choose);
    for (int i = 0; i < count; i++)
    {
        float score;
        if (choose == 1)
            score = stu[i].c;
        else if (choose == 2)
            score = stu[i].math;
        else
            score = stu[i].english;

        if (score >= 90)
            excellent++;
        else if (score >= 80)
            good++;
        else if (score >= 70)
            mid++;
        else if (score >= 60)
            pass++;
        else
            fail++;
    }
    printf("优秀(90~100)：%d\n", excellent);
    printf("良好(80~89)：%d\n", good);
    printf("中等(70~79)：%d\n", mid);
    printf("及格(60~69)：%d\n", pass);
    printf("不及格(<60)：%d\n", fail);
}

// （7）修改或者删除学生信息
void modifyDel()
{
    char key[20];
    int op;
    printf("输入要操作的学生学号：");
    scanf("%s", key);
    int pos = -1;
    for (int i = 0; i < count; i++)
    {
        if (strcmp(stu[i].id, key) == 0)
        {
            pos = i;
            break;
        }
    }
    if (pos == -1)
    {
        printf("不存在该学生\n");
        return;
    }
    printf("1-修改信息   2-删除学生：");
    scanf("%d", &op);
    if (op == 1)
    {
        printf("输入新姓名 C 高数 英语：");
        scanf("%s %f %f %f", stu[pos].name, &stu[pos].c, &stu[pos].math, &stu[pos].english);
        printf("修改成功\n");
    }
    else if (op == 2)
    {
        // 删除：后面学生往前挪
        for (int i = pos; i < count - 1; i++)
        {
            stu[i] = stu[i + 1];
        }
        count--;
        printf("删除成功\n");
    }
}

// （8）保存数据到文件
void saveToFile()
{
    FILE *fp = fopen("student.txt", "w");
    if (fp == NULL)
    {
        printf("保存失败\n");
        return;
    }
    fprintf(fp, "%d\n", count);
    for (int i = 0; i < count; i++)
    {
        fprintf(fp, "%s %s %.2f %.2f %.2f\n",
                stu[i].id, stu[i].name, stu[i].c, stu[i].math, stu[i].english);
    }
    fclose(fp);
    printf("数据已保存到 student.txt\n");
}

// （8）程序启动时加载文件数据
void loadFromFile()
{
    FILE *fp = fopen("student.txt", "r");
    if (fp == NULL)
        return;
    fscanf(fp, "%d", &count);
    for (int i = 0; i < count; i++)
    {
        fscanf(fp, "%s %s %f %f %f",
               stu[i].id, stu[i].name, &stu[i].c, &stu[i].math, &stu[i].english);
    }
    fclose(fp);
}

int main(void)
{
    int choice;
    loadFromFile(); // 启动先加载文件

    while (1)
    {
        printf("\n====学生信息管理系统====\n");
        printf("1 添加学生\n");
        printf("2 计算每个学生总分、平均分\n");
        printf("3 计算各门课程平均分\n");
        printf("4 按总分排序\n");
        printf("5 学号/姓名查找学生\n");
        printf("6 按单科成绩排序\n");
        printf("7 统计分数段\n");
        printf("8 修改、删除学生\n");
        printf("9 保存数据到文件\n");
        printf("0 退出程序\n");
        printf("请输入功能编号：");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addStudent();
            break;
        case 2:
            calcSumAvg();
            break;
        case 3:
            calcCourseAvg();
            break;
        case 4:
            sortByTotal();
            break;
        case 5:
            searchStudent();
            break;
        case 6:
            sortBySingle();
            break;
        case 7:
            statScoreRange();
            break;
        case 8:
            modifyDel();
            break;
        case 9:
            saveToFile();
            break;
        case 0:
            saveToFile();
            printf("已保存，程序退出\n");
            return 0;
        default:
            printf("输入选项无效，请重新输入\n");
        }
    }
}
