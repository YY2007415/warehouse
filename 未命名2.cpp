#include <stdio.h>
#include <stdlib.h>
struct Node
{
    int num;
    struct Node *next;
};
struct Node *head=NULL;
int n=1;
void add()
{
    struct Node *p,*s;
    s=(struct Node*)malloc(sizeof(struct Node));
    s->num=n;
    s->next=NULL;
    if(head==NULL) head=s;
    else
    {
        p=head;
        while(p->next) p=p->next;
        p->next=s;
    }
    printf("您的号码：%d\n",n++);
}
void call()
{
    if(head==NULL)
    {
        printf("无人排队\n");
        return;
    }
    struct Node *p=head;
    printf("请%d号\n",p->num);
    head=head->next;
    free(p);
}
void find()
{
    int x,i=0;
    struct Node *p=head;
    printf("输入号码：");
    scanf("%d",&x);
    while(p)
    {
        if(p->num==x)
        {
            printf("前面有%d人\n",i);
            return;
        }
        p=p->next;
        i++;
    }
    printf("无此号码\n");
}
void show()
{
    struct Node *p=head;
    while(p)
    {
        printf("%d ",p->num);
        p=p->next;
    }
    printf("\n");
}
int main()
{
    int c;
    while(1)
    {
        printf("\n1取号 2叫号 3查询 4显示 0退出\n");
        scanf("%d",&c);
        if(c==1) add();
        else if(c==2) call();
        else if(c==3) find();
        else if(c==4) show();
        else if(c==0) break;
    }
    return 0;
}
