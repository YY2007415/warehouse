#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <float.h>

#define NAME_LEN 48
#define LINE_BUF 256

typedef struct StuNode {
    int id;
    char name[NAME_LEN + 1];
    float score;
    struct StuNode *l, *r;
} StuNode, *BSTree;

/* Utility: read a line from stdin into buf, strip newline. Returns 1 on success, 0 on EOF. */
static int read_line(char *buf, size_t size) {
    if (!fgets(buf, (int)size, stdin)) return 0;
    size_t ln = strlen(buf);
    if (ln > 0 && buf[ln - 1] == '\n') buf[ln - 1] = '\0';
    return 1;
}

/* Read integer with prompt. Re-prompts until valid or EOF. */
static int prompt_int(const char *prompt, int *out) {
    char line[LINE_BUF];
    while (1) {
        if (prompt) printf("%s", prompt);
        if (!read_line(line, sizeof(line))) return 0;
        if (sscanf(line, "%d", out) == 1) return 1;
        printf("无效的整数输入，请重试。\n");
    }
}

/* Read float with prompt. Re-prompts until valid or EOF. */
static int prompt_float(const char *prompt, float *out) {
    char line[LINE_BUF];
    while (1) {
        if (prompt) printf("%s", prompt);
        if (!read_line(line, sizeof(line))) return 0;
        if (sscanf(line, "%f", out) == 1) return 1;
        printf("无效的浮点数输入，请重试。\n");
    }
}

/* Read string with prompt (may contain spaces). */
static int prompt_string(const char *prompt, char *out, size_t maxlen) {
    char line[LINE_BUF];
    if (prompt) printf("%s", prompt);
    if (!read_line(line, sizeof(line))) return 0;
    /* truncate if too long */
    strncpy(out, line, maxlen);
    out[maxlen] = '\0';
    return 1;
}

/* Create a new node */
static StuNode *create_node(int id, const char *name, float score) {
    StuNode *p = (StuNode *)malloc(sizeof(StuNode));
    if (!p) {
        fprintf(stderr, "内存分配失败。\n");
        exit(EXIT_FAILURE);
    }
    p->id = id;
    strncpy(p->name, name ? name : "", NAME_LEN);
    p->name[NAME_LEN] = '\0';
    p->score = score;
    p->l = p->r = NULL;
    return p;
}

/* Insert by student id (unique). If id exists, no insert and print message. */
static BSTree insert_node(BSTree root, int id, const char *name, float score) {
    if (root == NULL) {
        return create_node(id, name, score);
    }
    if (id < root->id) {
        root->l = insert_node(root->l, id, name, score);
    } else if (id > root->id) {
        root->r = insert_node(root->r, id, name, score);
    } else {
        printf("插入失败：学号 %d 已存在（姓名：%s，成绩：%.2f）。\n", id, root->name, root->score);
        /* no change */
    }
    return root;
}

/* Search by id */
static StuNode *search_node(BSTree root, int id) {
    while (root) {
        if (id == root->id) return root;
        if (id < root->id) root = root->l;
        else root = root->r;
    }
    return NULL;
}

/* Find minimum node (leftmost) in subtree */
static StuNode *find_min(BSTree root) {
    if (!root) return NULL;
    while (root->l) root = root->l;
    return root;
}

/* Delete node by id, return new subtree root */
static BSTree delete_node(BSTree root, int id) {
    if (!root) return NULL;
    if (id < root->id) {
        root->l = delete_node(root->l, id);
    } else if (id > root->id) {
        root->r = delete_node(root->r, id);
    } else {
        /* found node to delete */
        if (!root->l && !root->r) {
            /* leaf */
            free(root);
            return NULL;
        } else if (!root->l) {
            StuNode *tmp = root->r;
            free(root);
            return tmp;
        } else if (!root->r) {
            StuNode *tmp = root->l;
            free(root);
            return tmp;
        } else {
            /* two children: replace with inorder successor (min of right subtree) */
            StuNode *succ = find_min(root->r);
            /* copy successor data */
            root->id = succ->id;
            strncpy(root->name, succ->name, NAME_LEN);
            root->name[NAME_LEN] = '\0';
            root->score = succ->score;
            /* delete successor node in right subtree */
            root->r = delete_node(root->r, succ->id);
        }
    }
    return root;
}

/* In-order traversal printing (ascending by id) */
static void inorder_print(BSTree root) {
    if (!root) return;
    inorder_print(root->l);
    printf("学号: %d\t姓名: %s\t成绩: %.2f\n", root->id, root->name, root->score);
    inorder_print(root->r);
}

/* Statistics traversal: compute count, sum, max, min */
static void stat_traverse(BSTree root, int *count, double *sum, float *max, float *min) {
    if (!root) return;
    stat_traverse(root->l, count, sum, max, min);
    (*count)++;
    *sum += root->score;
    if (root->score > *max) *max = root->score;
    if (root->score < *min) *min = root->score;
    stat_traverse(root->r, count, sum, max, min);
}

/* Free whole tree */
static void free_tree(BSTree root) {
    if (!root) return;
    free_tree(root->l);
    free_tree(root->r);
    free(root);
}

/* Menu display */
static void print_menu(void) {
    puts("\n===== 二叉排序树学生成绩管理系统 =====");
    puts("1. 添加学生信息");
    puts("2. 根据学号查找学生");
    puts("3. 修改学生成绩");
    puts("4. 根据学号删除学生");
    puts("5. 按学号升序打印所有学生成绩单");
    puts("6. 统计：平均分 / 最高分 / 最低分");
    puts("0. 退出");
    printf("请输入操作序号：");
}

int main(void) {
    BSTree root = NULL;
    char line[LINE_BUF];
    int running = 1;

    while (running) {
        print_menu();
        if (!read_line(line, sizeof(line))) break;
        int choice;
        if (sscanf(line, "%d", &choice) != 1) {
            printf("无效的选择。请输入菜单中的数字。\n");
            continue;
        }

        switch (choice) {
            case 1: { /* Add */
                int id;
                char name[NAME_LEN + 1];
                float sc;
                if (!prompt_int("请输入学号（整数）：", &id)) { running = 0; break; }
                if (!prompt_string("请输入姓名：", name, NAME_LEN)) { running = 0; break; }
                if (!prompt_float("请输入成绩（浮点数）：", &sc)) { running = 0; break; }
                root = insert_node(root, id, name, sc);
                break;
            }
            case 2: { /* Lookup */
                int id;
                if (!prompt_int("请输入要查找的学号：", &id)) { running = 0; break; }
                StuNode *p = search_node(root, id);
                if (p) {
                    printf("找到：学号:%d 姓名:%s 成绩:%.2f\n", p->id, p->name, p->score);
                } else {
                    printf("未找到学号 %d。\n", id);
                }
                break;
            }
            case 3: { /* Modify score */
                int id;
                if (!prompt_int("请输入要修改成绩的学号：", &id)) { running = 0; break; }
                StuNode *p = search_node(root, id);
                if (!p) {
                    printf("未找到学号 %d。\n", id);
                } else {
                    float newsc;
                    printf("当前：学号:%d 姓名:%s 成绩:%.2f\n", p->id, p->name, p->score);
                    if (!prompt_float("请输入新的成绩：", &newsc)) { running = 0; break; }
                    p->score = newsc;
                    printf("成绩已更新。\n");
                }
                break;
            }
            case 4: { /* Delete */
                int id;
                if (!prompt_int("请输入要删除的学号：", &id)) { running = 0; break; }
                if (!search_node(root, id)) {
                    printf("未找到学号 %d，未删除。\n", id);
                } else {
                    root = delete_node(root, id);
                    printf("学号 %d 已删除（如果存在）。\n", id);
                }
                break;
            }
            case 5: { /* Print all In-order */
                if (!root) {
                    printf("系统中没有学生记录。\n");
                } else {
                    puts("所有学生（按学号升序）：");
                    inorder_print(root);
                }
                break;
            }
            case 6: { /* Statistics */
                if (!root) {
                    printf("系统中没有学生，无法统计。\n");
                } else {
                    int count = 0;
                    double sum = 0.0;
                    float max = -FLT_MAX;
                    float min = FLT_MAX;
                    stat_traverse(root, &count, &sum, &max, &min);
                    if (count == 0) {
                        printf("系统中没有学生，无法统计。\n");
                    } else {
                        printf("总人数: %d  平均分: %.2f  最高分: %.2f  最低分: %.2f\n",
                               count, (double)sum / count, max, min);
                    }
                }
                break;
            }
            case 0:
                running = 0;
                break;
            default:
                printf("未知选项。请选择菜单中的数字。\n");
                break;
        }
    }

    free_tree(root);
    puts("退出系统。再见。");
    return 0;
}
