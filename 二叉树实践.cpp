#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN_SCORE 0
#define MAX_SCORE 100
#define MAX_NUM 200

// 二叉树节点（学号排序用）
typedef struct StuNode
{
    int id;
    char name[20];
    float score;
    struct StuNode *lchild;
    struct StuNode *rchild;
}StuNode, *BSTree;

// 学生数组结构体（成绩排序用）
typedef struct
{
    int id;
    char name[20];
    float score;
}Student;

// 函数声明
int IsExist(BSTree T, int id);
BSTree Insert(BSTree T, int id, char *name, float sc);
void InOrderId(BSTree T);
void TreeToArr(BSTree T, Student s[], int *len);
void SortScoreHighToLow(Student s[], int len);
void GetStat(BSTree T, int *total, float *max, float *min, float *avg);
void FileLoad(BSTree *T, const char *path);
void FileSave(BSTree T, const char *path);
void FreeTree(BSTree T);

//=====【新增1：增删改查、菜单函数声明】=====
void ShowMenu();
void SearchStu(BSTree T, int id);          // 查
BSTree DeleteNode(BSTree T, int id);       // 删
int ModifyStu(BSTree T, int id);           // 改
//=====新增结束=====

//=====【修改main函数：菜单交互主逻辑】=====
int main()
{
    BSTree root = NULL;
    Student stuArr[MAX_NUM];
    int stuCount = 0;
    int totalPeople;
    float maxSc, minSc, avgSc;
    int choice, inputId;
    char inputName[20];
    float inputScore;

    while (1)
    {
        ShowMenu();
        printf("请输入功能选项：");
        scanf("%d", &choice);
        switch (choice)
        {
            case 1:
                // 导入文件
                printf("\n正在读取 stu.txt 学生数据...\n");
                FileLoad(&root, "stu.txt");
                break;
            case 2:
                // 增：手动新增学生
                printf("请输入学号 姓名 成绩：");
                scanf("%d %s %f", &inputId, inputName, &inputScore);
                if(inputId <= 0 || inputScore < 0 || inputScore > 100)
                {
                    printf("学号或成绩非法！\n");
                    break;
                }
                if(IsExist(root, inputId))
                {
                    printf("该学号已存在，新增失败！\n");
                    break;
                }
                root = Insert(root, inputId, inputName, inputScore);
                printf("新增学生成功！\n");
                break;
            case 3:
                // 查：按学号查找
                printf("请输入要查询的学号：");
                scanf("%d", &inputId);
                SearchStu(root, inputId);
                break;
            case 4:
                // 改：修改学生信息
                printf("请输入要修改的学号：");
                scanf("%d", &inputId);
                if(!ModifyStu(root, inputId))
                    printf("修改失败，无此学生\n");
                else
                    printf("信息修改完成\n");
                break;
            case 5:
                // 删：按学号删除
                printf("请输入要删除的学号：");
                scanf("%d", &inputId);
                root = DeleteNode(root, inputId);
                printf("删除操作执行完毕\n");
                break;
            case 6:
                // 按学号升序输出
                printf("\n【按学号从小到大排序】\n");
                InOrderId(root);
                break;
            case 7:
                // 按成绩降序输出
                stuCount = 0;
                TreeToArr(root, stuArr, &stuCount);
                printf("\n【按成绩从高到低排序】\n");
                SortScoreHighToLow(stuArr, stuCount);
                for(int i = 0; i < stuCount; i++)
                {
                    printf("学号：%d  姓名：%s  成绩：%.2f\n",stuArr[i].id,stuArr[i].name,stuArr[i].score);
                }
                break;
            case 8:
                // 成绩统计
                printf("\n【成绩统计信息】\n");
                GetStat(root, &totalPeople, &maxSc, &minSc, &avgSc);
                if(totalPeople > 0)
                {
                    printf("学生总人数：%d\n",totalPeople);
                    printf("最高成绩：%.2f\n",maxSc);
                    printf("最低成绩：%.2f\n",minSc);
                    printf("平均成绩：%.2f\n",avgSc);
                }
                else
                {
                    printf("暂无学生数据\n");
                }
                break;
            case 9:
                // 保存文件
                printf("\n正在保存所有数据到stu.txt...\n");
                FileSave(root, "stu.txt");
                printf("保存成功\n");
                break;
            case 0:
                // 退出程序
                FreeTree(root);
                printf("\n已释放内存，程序退出！\n");
                return 0;
            default:
                printf("输入选项无效，请重新选择！\n");
        }
        printf("\n---------------------------------\n");
    }
}
//=====main修改结束=====

// 判断学号是否重复
int IsExist(BSTree T, int id)
{
    if(T == NULL)
        return 0;
    if(T->id == id)
        return 1;
    else if(id < T->id)
        return IsExist(T->lchild, id);
    else
        return IsExist(T->rchild, id);
}

// 二叉树插入 学号小左大右
BSTree Insert(BSTree T, int id, char *name, float sc)
{
    if(T == NULL)
    {
        StuNode *p = (StuNode *)malloc(sizeof(StuNode));
        p->id = id;
        strcpy(p->name, name);
        p->score = sc;
        p->lchild = NULL;
        p->rchild = NULL;
        return p;
    }
    if(id < T->id)
        T->lchild = Insert(T->lchild, id, name, sc);
    else
        T->rchild = Insert(T->rchild, id, name, sc);
    return T;
}

// 中序遍历 学号升序输出
void InOrderId(BSTree T)
{
    if(T != NULL)
    {
        InOrderId(T->lchild);
        printf("学号：%d  姓名：%s  成绩：%.2f\n",T->id,T->name,T->score);
        InOrderId(T->rchild);
    }
}

// 二叉树数据转数组
void TreeToArr(BSTree T, Student s[], int *len)
{
    if(T == NULL)
        return;
    TreeToArr(T->lchild, s, len);
    s[*len].id = T->id;
    strcpy(s[*len].name, T->name);
    s[*len].score = T->score;
    (*len)++;
    TreeToArr(T->rchild, s, len);
}

// 成绩降序排序（冒泡）
void SortScoreHighToLow(Student s[], int len)
{
    for(int i = 0; i < len - 1; i++)
    {
        for(int j = 0; j < len - 1 - i; j++)
        {
            if(s[j].score < s[j+1].score)
            {
                Student temp = s[j];
                s[j] = s[j+1];
                s[j+1] = temp;
            }
        }
    }
}

// 成绩统计
void GetStat(BSTree T, int *total, float *max, float *min, float *avg)
{
    static int cnt = 0;
    static float sum = 0;
    static float maxs = 0;
    static float mins = 100;

    if(T == NULL)
    {
        *total = cnt;
        if(cnt == 0)
        {
            cnt = 0; sum = 0; maxs = 0; mins = 100;
            return;
        }
        *max = maxs;
        *min = mins;
        *avg = sum / cnt;
        cnt = 0; sum = 0; maxs = 0; mins = 100;
        return;
    }
    cnt++;
    sum += T->score;
    if(T->score > maxs) maxs = T->score;
    if(T->score < mins) mins = T->score;
    GetStat(T->lchild, total, max, min, avg);
    GetStat(T->rchild, total, max, min, avg);
}

// 读取文件导入数据
void FileLoad(BSTree *T, const char *path)
{
    FILE *fp = fopen(path, "r");
    if(fp == NULL)
    {
        printf("未找到 stu.txt 文件！\n");
        return;
    }
    int id;
    char name[20];
    float sc;
    int ok = 0, err = 0;
    while(fscanf(fp,"%d %s %f",&id,name,&sc) != EOF)
    {
        if(id <= 0 || sc < 0 || sc > 100 || IsExist(*T,id))
        {
            err++;
            continue;
        }
        *T = Insert(*T, id, name, sc);
        ok++;
    }
    fclose(fp);
    printf("成功导入：%d 条  无效数据：%d 条\n",ok,err);
}

// 保存数据到文件
void FileSave(BSTree T, const char *path)
{
    FILE *fp = fopen(path, "w");
    if(fp == NULL)
        return;
    if(T != NULL)
    {
        FileSave(T->lchild, path);
        fprintf(fp,"%d %s %.2f\n",T->id,T->name,T->score);
        FileSave(T->rchild, path);
    }
    fclose(fp);
}

// 释放整棵树内存
void FreeTree(BSTree T)
{
    if(T != NULL)
    {
        FreeTree(T->lchild);
        FreeTree(T->rchild);
        free(T);
    }
}

//=====【新增2：完整增删改查、菜单函数（代码末尾全部新增）】=====
// 打印功能菜单
void ShowMenu()
{
    printf("========学生成绩管理系统========\n");
    printf("1. 从文件导入学生数据\n");
    printf("2. 新增学生【增】\n");
    printf("3. 按学号查询学生【查】\n");
    printf("4. 修改学生信息【改】\n");
    printf("5. 删除指定学号学生【删】\n");
    printf("6. 按学号升序全部输出\n");
    printf("7. 按成绩降序全部输出\n");
    printf("8. 成绩统计分析\n");
    printf("9. 保存数据到stu.txt\n");
    printf("0. 退出程序\n");
    printf("================================\n");
}

// 查询：按学号查找学生
void SearchStu(BSTree T, int id)
{
    if(T == NULL)
    {
        printf("未找到该学号学生\n");
        return;
    }
    if(T->id == id)
    {
        printf("学号：%d 姓名：%s 成绩：%.2f\n", T->id, T->name, T->score);
        return;
    }
    if(id < T->id)
        SearchStu(T->lchild, id);
    else
        SearchStu(T->rchild, id);
}

// 修改：输入学号更新姓名、成绩
int ModifyStu(BSTree T, int id)
{
    if(T == NULL)
        return 0;
    if(T->id == id)
    {
        char newName[20];
        float newScore;
        printf("当前信息：%d %s %.2f\n", T->id, T->name, T->score);
        printf("输入新姓名、新成绩：");
        scanf("%s %f", newName, &newScore);
        if(newScore >= 0 && newScore <= 100)
        {
            strcpy(T->name, newName);
            T->score = newScore;
            return 1;
        }
        printf("成绩不合法，修改失败\n");
        return 0;
    }
    if(id < T->id)
        return ModifyStu(T->lchild, id);
    else
        return ModifyStu(T->rchild, id);
}

// 删除：二叉排序树删除节点
BSTree DeleteNode(BSTree T, int id)
{
    if (T == NULL)
    {
        printf("无此学号，删除失败\n");
        return T;
    }
    if (id == T->id)
    {
        StuNode *p, *q;
        // 叶子节点
        if (T->lchild == NULL && T->rchild == NULL)
        {
            free(T);
            return NULL;
        }
        // 只有右孩子
        if (T->lchild == NULL)
        {
            p = T->rchild;
            free(T);
            return p;
        }
        // 只有左孩子
        if (T->rchild == NULL)
        {
            p = T->lchild;
            free(T);
            return p;
        }
        // 左右都有，取左子树最大值替换
        p = T->lchild;
        q = T;
        while (p->rchild != NULL)
        {
            q = p;
            p = p->rchild;
        }
        T->id = p->id;
        strcpy(T->name, p->name);
        T->score = p->score;
        if (q != T)
            q->rchild = p->lchild;
        else
            q->lchild = p->lchild;
        free(p);
        return T;
    }
    if (id < T->id)
        T->lchild = DeleteNode(T->lchild, id);
    else
        T->rchild = DeleteNode(T->rchild, id);
    return T;
}
//=====新增结束=====

