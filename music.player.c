#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 64
#define SINGER_LEN 64

/* ===================== 歌曲结构体 ===================== */
typedef struct Song {
    int id;                 // 歌曲编号
    char name[NAME_LEN];    // 歌名
    char singer[SINGER_LEN]; // 歌手
    int duration;           // 时长，单位：秒
} Song;

/* ===================== 单链表：歌曲库 ===================== */
typedef struct ListNode {
    Song data;
    struct ListNode *next;
} ListNode;

void initList(ListNode **head) {
    *head = NULL;
}

ListNode *createListNode(Song s) {
    ListNode *node = (ListNode *)malloc(sizeof(ListNode));
    if (node == NULL) {
        printf("内存分配失败！\n");
        exit(1);
    }
    node->data = s;
    node->next = NULL;
    return node;
}

// 添加歌曲，id 重复返回 -1，成功返回 0
int addSong(ListNode **head, Song s) {
    if (findSongById(*head, s.id) != NULL) {
        return -1;
    }

    ListNode *node = createListNode(s);
    if (*head == NULL) {
        *head = node;
        return 0;
    }

    ListNode *p = *head;
    while (p->next != NULL) {
        p = p->next;
    }
    p->next = node;
    return 0;
}

// 按 id 删除歌曲，成功返回 0，未找到返回 -1
int deleteSongById(ListNode **head, int id) {
    if (*head == NULL) {
        return -1;
    }

    ListNode *cur = *head;
    ListNode *prev = NULL;

    while (cur != NULL && cur->data.id != id) {
        prev = cur;
        cur = cur->next;
    }

    if (cur == NULL) {
        return -1;
    }

    if (prev == NULL) {
        *head = cur->next;
    } else {
        prev->next = cur->next;
    }

    free(cur);
    return 0;
}

// 按 id 查找歌曲
ListNode *findSongById(ListNode *head, int id) {
    ListNode *p = head;
    while (p != NULL) {
        if (p->data.id == id) {
            return p;
        }
        p = p->next;
    }
    return NULL;
}

// 按歌名模糊查找
void findSongByName(ListNode *head, const char *keyword) {
    ListNode *p = head;
    int found = 0;

    while (p != NULL) {
        if (strstr(p->data.name, keyword) != NULL) {
            printSong(p->data);
            found = 1;
        }
        p = p->next;
    }

    if (!found) {
        printf("未找到包含“%s”的歌曲。\n", keyword);
    }
}

void printSong(Song s) {
    char timeBuf[16];
    formatDuration(s.duration, timeBuf, sizeof(timeBuf));
    printf("ID:%-4d 歌名:%-20s 歌手:%-12s 时长:%s\n",
           s.id, s.name, s.singer, timeBuf);
}

void printAllSongs(ListNode *head) {
    if (head == NULL) {
        printf("歌曲库为空。\n");
        return;
    }

    printf("\n========== 歌曲库 ==========\n");
    ListNode *p = head;
    while (p != NULL) {
        printSong(p->data);
        p = p->next;
    }
}

void freeList(ListNode **head) {
    ListNode *p = *head;
    while (p != NULL) {
        ListNode *tmp = p;
        p = p->next;
        free(tmp);
    }
    *head = NULL;
}

/* ===================== 链式队列：播放队列 ===================== */
typedef struct QNode {
    Song data;
    struct QNode *next;
} QNode;

typedef struct Queue {
    QNode *front;
    QNode *rear;
    int size;
} Queue;

void initQueue(Queue *q) {
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
}

int isQueueEmpty(Queue *q) {
    return q->front == NULL;
}

QNode *createQNode(Song s) {
    QNode *node = (QNode *)malloc(sizeof(QNode));
    if (node == NULL) {
        printf("内存分配失败！\n");
        exit(1);
    }
    node->data = s;
    node->next = NULL;
    return node;
}

// 队尾入队
void enQueue(Queue *q, Song s) {
    QNode *node = createQNode(s);

    if (q->rear == NULL) {
        q->front = q->rear = node;
    } else {
        q->rear->next = node;
        q->rear = node;
    }
    q->size++;
}

// 队头入队，用于“上一首”回退后把当前歌曲放回队列
void enQueueFront(Queue *q, Song s) {
    QNode *node = createQNode(s);

    if (q->front == NULL) {
        q->front = q->rear = node;
    } else {
        node->next = q->front;
        q->front = node;
    }
    q->size++;
}

// 队头出队，调用前需保证队列非空
Song deQueue(Queue *q) {
    Song s = q->front->data;
    QNode *tmp = q->front;

    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }

    free(tmp);
    q->size--;
    return s;
}

Song getFront(Queue *q) {
    return q->front->data;
}

void printQueue(Queue *q) {
    if (isQueueEmpty(q)) {
        printf("播放队列为空。\n");
        return;
    }

    printf("\n========== 播放队列（共 %d 首） ==========\n", q->size);
    QNode *p = q->front;
    int index = 1;
    while (p != NULL) {
        printf("%d. ", index++);
        printSong(p->data);
        p = p->next;
    }
}

void clearQueue(Queue *q) {
    while (!isQueueEmpty(q)) {
        deQueue(q);
    }
}

void destroyQueue(Queue *q) {
    clearQueue(q);
}

/* ===================== 链式栈：播放历史 ===================== */
typedef struct SNode {
    Song data;
    struct SNode *next;
} SNode;

typedef struct Stack {
    SNode *top;
    int size;
} Stack;

void initStack(Stack *s) {
    s->top = NULL;
    s->size = 0;
}

int isStackEmpty(Stack *s) {
    return s->top == NULL;
}

SNode *createSNode(Song s) {
    SNode *node = (SNode *)malloc(sizeof(SNode));
    if (node == NULL) {
        printf("内存分配失败！\n");
        exit(1);
    }
    node->data = s;
    node->next = NULL;
    return node;
}

void push(Stack *s, Song song) {
    SNode *node = createSNode(song);
    node->next = s->top;
    s->top = node;
    s->size++;
}

// 出栈，调用前需保证栈非空
Song pop(Stack *s) {
    Song data = s->top->data;
    SNode *tmp = s->top;

    s->top = s->top->next;
    free(tmp);
    s->size--;
    return data;
}

Song getTop(Stack *s) {
    return s->top->data;
}

void printStack(Stack *s) {
    if (isStackEmpty(s)) {
        printf("播放历史为空。\n");
        return;
    }

    printf("\n========== 播放历史（共 %d 首，最新在前） ==========\n", s->size);
    SNode *p = s->top;
    int index = 1;
    while (p != NULL) {
        printf("%d. ", index++);
        printSong(p->data);
        p = p->next;
    }
}

void clearStack(Stack *s) {
    while (!isStackEmpty(s)) {
        pop(s);
    }
}

void destroyStack(Stack *s) {
    clearStack(s);
}

/* ===================== 工具函数 ===================== */
void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void formatDuration(int sec, char *buf, size_t size) {
    int minute = sec / 60;
    int second = sec % 60;
    snprintf(buf, size, "%02d:%02d", minute, second);
}

void printMenu(void) {
    printf("\n========== 音乐播放器 ==========\n");
    printf("1. 添加歌曲到歌曲库\n");
    printf("2. 删除歌曲（按 ID）\n");
    printf("3. 查找歌曲（按 ID）\n");
    printf("4. 查找歌曲（按歌名）\n");
    printf("5. 显示全部歌曲\n");
    printf("6. 添加歌曲到播放队列\n");
    printf("7. 查看播放队列\n");
    printf("8. 清空播放队列\n");
    printf("9. 播放下一首\n");
    printf("10. 播放上一首（历史回退）\n");
    printf("11. 查看播放历史\n");
    printf("0. 退出系统\n");
    printf("请输入选项：");
}

/* ===================== 主函数 ===================== */
int main(void) {
    ListNode *songList = NULL;
    Queue playQueue;
    Stack history;

    initList(&songList);
    initQueue(&playQueue);
    initStack(&history);

    // 预置示例歌曲
    Song demo1 = {1, "晴天", "周杰伦", 269};
    Song demo2 = {2, "稻香", "周杰伦", 223};
    Song demo3 = {3, "光年之外", "邓紫棋", 235};
    Song demo4 = {4, "起风了", "买辣椒也用券", 326};

    addSong(&songList, demo1);
    addSong(&songList, demo2);
    addSong(&songList, demo3);
    addSong(&songList, demo4);

    Song current;
    int hasCurrent = 0;
    int choice;

    while (1) {
        printMenu();

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("输入无效，请输入数字！\n");
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1: {
                Song s;
                printf("请输入歌曲 ID：");
                scanf("%d", &s.id);
                clearInputBuffer();

                printf("请输入歌名：");
                fgets(s.name, sizeof(s.name), stdin);
                s.name[strcspn(s.name, "\n")] = '\0';

                printf("请输入歌手：");
                fgets(s.singer, sizeof(s.singer), stdin);
                s.singer[strcspn(s.singer, "\n")] = '\0';

                printf("请输入时长（秒）：");
                scanf("%d", &s.duration);
                clearInputBuffer();

                if (addSong(&songList, s) == 0) {
                    printf("添加成功！\n");
                } else {
                    printf("添加失败：ID %d 已存在。\n", s.id);
                }
                break;
            }

            case 2: {
                int id;
                printf("请输入要删除的歌曲 ID：");
                scanf("%d", &id);
                clearInputBuffer();

                if (deleteSongById(&songList, id) == 0) {
                    printf("删除成功！\n");
                } else {
                    printf("未找到 ID 为 %d 的歌曲。\n", id);
                }
                break;
            }

            case 3: {
                int id;
                printf("请输入要查找的歌曲 ID：");
                scanf("%d", &id);
                clearInputBuffer();

                ListNode *node = findSongById(songList, id);
                if (node != NULL) {
                    printSong(node->data);
                } else {
                    printf("未找到该歌曲。\n");
                }
                break;
            }

            case 4: {
                char keyword[NAME_LEN];
                printf("请输入歌名关键词：");
                fgets(keyword, sizeof(keyword), stdin);
                keyword[strcspn(keyword, "\n")] = '\0';
                findSongByName(songList, keyword);
                break;
            }

            case 5:
                printAllSongs(songList);
                break;

            case 6: {
                int id;
                printf("请输入要加入播放队列的歌曲 ID：");
                scanf("%d", &id);
                clearInputBuffer();

                ListNode *node = findSongById(songList, id);
                if (node == NULL) {
                    printf("歌曲库中不存在该 ID。\n");
                } else {
                    enQueue(&playQueue, node->data);
                    printf("已加入播放队列：");
                    printSong(node->data);
                }
                break;
            }

            case 7:
                printQueue(&playQueue);
                break;

            case 8:
                clearQueue(&playQueue);
                printf("播放队列已清空。\n");
                break;

            case 9: {
                if (isQueueEmpty(&playQueue)) {
                    printf("播放队列为空，没有可播放的歌曲。\n");
                    break;
                }

                // 当前歌曲进入历史栈
                if (hasCurrent) {
                    push(&history, current);
                }

                current = deQueue(&playQueue);
                hasCurrent = 1;

                printf("▶ 正在播放：");
                printSong(current);
                break;
            }

            case 10: {
                if (isStackEmpty(&history)) {
                    printf("没有可回退的播放历史。\n");
                    break;
                }

                // 当前歌曲放回队首，方便下一首继续播放
                if (hasCurrent) {
                    enQueueFront(&playQueue, current);
                }

                current = pop(&history);
                hasCurrent = 1;

                printf("⏮ 已回退，正在播放：");
                printSong(current);
                break;
            }

            case 11:
                printStack(&history);
                break;

            case 0:
                printf("退出系统，释放资源...\n");
                freeList(&songList);
                destroyQueue(&playQueue);
                destroyStack(&history);
                return 0;

            default:
                printf("无效选项，请重新输入！\n");
                break;
        }
    }
}
