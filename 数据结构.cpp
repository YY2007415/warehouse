#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct StuNode{
    int id;
    char name[20];
    float score;
    struct StuNode *l,*r;
}StuNode,*BSTree;
int count = 0;
float sum = 0;
void Menu();
BSTree Insert(BSTree T,int id,char *name,float sc);
StuNode* Search(BSTree T,int id);
BSTree DeleteNode(BSTree T,int id);
void InOrder(BSTree T);
void StatScore(BSTree T,float *avg,float *max,float *min);
void ModifyScore(BSTree T,int id);
void Menu(){
    printf("\n=====二叉排序树学生成绩管理=====\n");
    printf("1.添加学生\n2.学号查询\n3.修改成绩\n4.删除学生\n5.升序打印成绩单\n6.成绩统计\n0.退出\n");
    printf("请输入操作：");
}
BSTree Insert(BSTree T,int id,char *name,float sc){
    if(T==NULL){
        StuNode *p = (StuNode*)malloc(sizeof(StuNode));
        p->id = id;
        strcpy(p->name,name);
        p->score = sc;
        p->l = p->r = NULL;
        return p;
    }
    if(id == T->id){
        printf("学号已存在！\n");
        return T;
    }
    if(id < T->id)
        T->l = Insert(T->l,id,name,sc);
    else
        T->r = Insert(T->r,id,name,sc);
    return T;
}
StuNode* Search(BSTree T,int id){
    if(T==NULL||T->id==id) return T;
    if(id<T->id) return Search(T->l,id);
    return Search(T->r,id);
}
StuNode* getMax(StuNode *p){
    while(p->r) p = p->r;
    return p;
}
BSTree DeleteNode(BSTree T,int id){
    if(T==NULL) return NULL;
    if(id < T->id)
        T->l = DeleteNode(T->l,id);
    else if(id > T->id)
        T->r = DeleteNode(T->r,id);
    else{
        if(!T->l || !T->r){
            StuNode *del = T;
            T = T->l?T->l:T->r;
            free(del);
        }
        else{
            StuNode *maxL = getMax(T->l);
            T->id = maxL->id;
            strcpy(T->name,maxL->name);
            T->score = maxL->score;
            T->l = DeleteNode(T->l,maxL->id);
        }
    }
    return T;
}
void InOrder(BSTree T){
    if(T){
        InOrder(T->l);
        printf("%d %s %.2f\n",T->id,T->name,T->score);
        InOrder(T->r);
    }
}
void StatScore(BSTree T,float *avg,float *max,float *min){
    if(!T) return;
    StatScore(T->l,avg,max,min);
    count++;
    sum += T->score;
    if(T->score > *max) *max = T->score;
    if(T->score < *min) *min = T->score;
    *avg = sum/count;
    StatScore(T->r,avg,max,min);
}
void ModifyScore(BSTree T,int id){
    StuNode *p = Search(T,id);
    if(!p){printf("未找到学生\n");return;}
    printf("输入新成绩：");
    scanf("%f",&p->score);
    printf("修改成功\n");
}
int main(){
    BSTree root = NULL;
    int op,id;
    char name[20];
    float sc,avg,max,min;
    while(1){
        Menu();
        scanf("%d",&op);
        switch(op){
            case 1:
                printf("学号 姓名 成绩：");
                scanf("%d%s%f",&id,name,&sc);
                root = Insert(root,id,name,sc);
                break;
            case 2:
                printf("输入查询学号：");
                scanf("%d",&id);
                if(Search(root,id)) printf("存在该学生\n");
                else printf("不存在\n");
                break;
            case 3:
                printf("输入修改学号：");
                scanf("%d",&id);
                ModifyScore(root,id);
                break;
            case 4:
                printf("输入删除学号：");
                scanf("%d",&id);
                root = DeleteNode(root,id);
                break;
            case 5:
                InOrder(root);
                break;
            case 6:
                count=0;sum=0;max=0;min=100;
                StatScore(root,&avg,&max,&min);
                printf("人数：%d 平均分：%.2f 最高：%.2f 最低：%.2f\n",count,avg,max,min);
                break;
            case 0:return 0;
        }
    }
    return 0;
}

