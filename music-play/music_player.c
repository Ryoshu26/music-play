/* 音乐播放器：单链表保存曲库，队列保存待播歌曲，栈保存播放历史。 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#define MAX_NAME_LEN 100
#define MAX_ARTIST_LEN 100
#define MAX_ALBUM_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char artist[MAX_ARTIST_LEN];
    char album[MAX_ALBUM_LEN];
} Song;

typedef struct ListNode {
    Song song;
    struct ListNode *next;
} ListNode;

typedef struct QueueNode {
    Song song;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *rear;
    int size;
} Queue;

typedef struct StackNode {
    Song song;
    struct StackNode *next;
} StackNode;

typedef struct {
    StackNode *top;
    int size;
} Stack;

static void printSong(int index, const Song *song)
{
    printf("%d. %s | %s | %s\n", index, song->name, song->artist, song->album);
}

/* 单链表：用指向链接的指针统一处理首节点和后续节点。 */
ListNode *createListNode(Song song)
{
    ListNode *node = malloc(sizeof *node);
    if (node) {
        node->song = song;
        node->next = NULL;
    }
    return node;
}

int addSongToList(ListNode **head, Song song)
{
    if (!head || !song.name[0]) return 0;
    while (*head) head = &(*head)->next;
    *head = createListNode(song);
    return *head != NULL;
}

ListNode *findSongInList(ListNode *head, const char *name)
{
    if (!name) return NULL;
    while (head && strcmp(head->song.name, name) != 0)
        head = head->next;
    return head;
}

int deleteSongFromList(ListNode **head, const char *name)
{
    if (!head || !name) return 0;
    while (*head && strcmp((*head)->song.name, name) != 0)
        head = &(*head)->next;
    if (!*head) return 0;

    ListNode *old = *head;
    *head = old->next;
    free(old);
    return 1;
}

void clearList(ListNode **head)
{
    if (!head) return;
    while (*head) {
        ListNode *old = *head;
        *head = old->next;
        free(old);
    }
}

void displayAllSongs(const ListNode *head)
{
    if (!head) {
        puts("歌曲列表为空！");
        return;
    }
    puts("歌曲列表  歌名 | 歌手 | 专辑");
    int i = 0;
    for (; head; head = head->next) printSong(++i, &head->song);
    printf("%s %d %s\n", "共", i, "首歌曲。");
}

void sortSongsByName(ListNode **head)
{
    if (!head || !*head) return;
    ListNode *end = NULL;
    int swapped;
    do {
        swapped = 0;
        ListNode *p = *head;
        while (p->next != end) {
            if (strcmp(p->song.name, p->next->song.name) > 0) {
                Song tmp = p->song;
                p->song = p->next->song;
                p->next->song = tmp;
                swapped = 1;
            }
            p = p->next;
        }
        end = p;
    } while (swapped);
}

int getListLength(const ListNode *head)
{
    int length = 0;
    for (; head; head = head->next) ++length;
    return length;
}

const Song *getRandomSong(const ListNode *head)
{
    int count = getListLength(head);
    if (!count) return NULL;
    int index = rand() % count;
    while (index-- > 0) head = head->next;
    return &head->song;
}

/* 入队时复制歌曲，修改或删除曲库中的节点不会产生悬空指针。 */
void initQueue(Queue *queue)
{
    if (!queue) return;
    queue->front = queue->rear = NULL;
    queue->size = 0;
}

int enqueue(Queue *queue, Song song)
{
    if (!queue) return 0;
    QueueNode *node = malloc(sizeof *node);
    if (!node) return 0;
    node->song = song;
    node->next = NULL;
    if (queue->rear) queue->rear->next = node;
    else queue->front = node;
    queue->rear = node;
    ++queue->size;
    return 1;
}

int dequeue(Queue *queue, Song *song)
{
    if (!queue || !queue->front || !song) return 0;
    QueueNode *old = queue->front;
    *song = old->song;
    queue->front = old->next;
    if (!queue->front) queue->rear = NULL;
    free(old);
    --queue->size;
    return 1;
}

void displayQueue(const Queue *queue)
{
    if (!queue || !queue->front) {
        puts("播放队列为空！");
        return;
    }
    printf("%s %d %s\n", "播放队列（共", queue->size, "首）  歌名 | 歌手 | 专辑");
    int i = 0;
    for (const QueueNode *p = queue->front; p; p = p->next)
        printSong(++i, &p->song);
}

void clearQueue(Queue *queue)
{
    Song song;
    while (dequeue(queue, &song)) {
        /* 出队时已经释放节点。 */
    }
}

/* 先收集节点地址，再随机交换歌曲。分配失败时原队列保持不变。 */
int shuffleQueue(Queue *queue)
{
    if (!queue || queue->size < 2) return 0;
    QueueNode **nodes = calloc((size_t)queue->size, sizeof *nodes);
    if (!nodes) return 0;
    int n = 0;
    for (QueueNode *p = queue->front; p; p = p->next)
        nodes[n++] = p;
    for (int i = n - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        Song tmp = nodes[i]->song;
        nodes[i]->song = nodes[j]->song;
        nodes[j]->song = tmp;
    }
    free(nodes);
    return 1;
}

/* 历史记录按最近播放优先，查看时不出栈。 */
void initStack(Stack *stack)
{
    if (!stack) return;
    stack->top = NULL;
    stack->size = 0;
}

int push(Stack *stack, Song song)
{
    if (!stack) return 0;
    StackNode *node = malloc(sizeof *node);
    if (!node) return 0;
    node->song = song;
    node->next = stack->top;
    stack->top = node;
    ++stack->size;
    return 1;
}

int pop(Stack *stack, Song *song)
{
    if (!stack || !stack->top || !song) return 0;
    StackNode *old = stack->top;
    *song = old->song;
    stack->top = old->next;
    free(old);
    --stack->size;
    return 1;
}

void displayStack(const Stack *stack)
{
    if (!stack || !stack->top) {
        puts("播放历史为空！");
        return;
    }
    printf("%s %d %s\n", "播放历史（共", stack->size, "首，最近在前）  歌名 | 歌手 | 专辑");
    int i = 0;
    for (const StackNode *p = stack->top; p; p = p->next)
        printSong(++i, &p->song);
}

void clearStack(Stack *stack)
{
    Song song;
    while (pop(stack, &song)) {
        /* 出栈时已经释放节点。 */
    }
}

/* 整行读取，超长时丢弃本行剩余内容，防止影响下一道提示。 */
static int readField(const char *prompt, char *dest, size_t capacity, int optional)
{
    for (;;) {
        fputs(prompt, stdout);
        fflush(stdout);
        if (!fgets(dest, (int)capacity, stdin)) return 0;
        size_t len = strcspn(dest, "\r\n");
        if (dest[len] == '\0') {
            int ch = getchar();
            if (ch != EOF && ch != '\n') {
                while (ch != EOF && ch != '\n') ch = getchar();
                printf("%s %u %s\n", "输入过长，最多", (unsigned)capacity - 1, "字节，请重新输入。");
                continue;
            }
        }
        dest[len] = '\0';
        if (strspn(dest, " \t") == len) {
            if (!optional) {
                puts("输入不能为空，请重新输入。");
                continue;
            }
            dest[0] = '\0';
        }
        return 1;
    }
}

static int readChoice(void)
{
    char line[32];
    if (!readField("请选择操作：", line, sizeof line, 0)) return -1;
    size_t i = strspn(line, " \t");
    if (line[i] < '0' || line[i] > '9') return -2;
    const char *tail = line + i + 1;
    if (tail[strspn(tail, " \t")]) return -2;
    return line[i] - '0';
}

int inputSong(Song *song)
{
    return song && readField("歌曲名称：", song->name, sizeof song->name, 0)
        && readField("歌手：", song->artist, sizeof song->artist, 0)
        && readField("专辑：", song->album, sizeof song->album, 0);
}

int modifySongInList(ListNode *head, const char *name)
{
    ListNode *node = findSongInList(head, name);
    if (!node) {
        puts("未找到歌曲！");
        return 0;
    }
    puts("当前信息（歌名 | 歌手 | 专辑）");
    printSong(1, &node->song);
    puts("直接回车保留原值。");
    Song edit = {0};
    if (!readField("新名称：", edit.name, sizeof edit.name, 1)
        || !readField("新歌手：", edit.artist, sizeof edit.artist, 1)
        || !readField("新专辑：", edit.album, sizeof edit.album, 1))
        return 0;

    /* 所有输入完成后一次更新，避免中途退出留下半条修改。 */
    if (!edit.name[0]) memcpy(edit.name, node->song.name, sizeof edit.name);
    if (!edit.artist[0]) memcpy(edit.artist, node->song.artist, sizeof edit.artist);
    if (!edit.album[0]) memcpy(edit.album, node->song.album, sizeof edit.album);
    node->song = edit;
    puts("修改成功！");
    return 1;
}

void showMainMenu(void)
{
    puts("\n========== 音乐播放器 ==========\n"
         "1. 歌曲管理\n2. 播放队列管理\n3. 播放历史查看\n"
         "4. 播放歌曲（队首）\n5. 随机播放（曲库）\n0. 退出程序");
}

void showSongMenu(void)
{
    puts("\n========== 歌曲管理 ==========\n"
         "1. 添加歌曲\n2. 删除歌曲\n3. 修改歌曲\n4. 查询歌曲\n"
         "5. 显示所有歌曲\n6. 按名称排序\n0. 返回主菜单");
}

void showQueueMenu(void)
{
    puts("\n========== 播放队列管理 ==========\n"
         "1. 添加歌曲到播放队列\n2. 显示播放队列\n"
         "3. 清空播放队列\n4. 随机打乱播放队列\n0. 返回主菜单");
}

static void manageSongs(ListNode **head)
{
    char name[MAX_NAME_LEN];
    for (;;) {
        Song song = {0};
        showSongMenu();
        switch (readChoice()) {
        case -1:
        case 0: return;
        case 1:
            if (!inputSong(&song)) return;
            puts(addSongToList(head, song) ? "添加成功！" : "添加失败，内存不足。");
            break;
        case 2:
            if (!readField("要删除的歌曲名称：", name, sizeof name, 0)) return;
            puts(deleteSongFromList(head, name) ? "删除成功！" : "未找到歌曲！");
            break;
        case 3:
            if (!readField("要修改的歌曲名称：", name, sizeof name, 0)) return;
            modifySongInList(*head, name);
            break;
        case 4: {
            if (!readField("要查询的歌曲名称：", name, sizeof name, 0)) return;
            ListNode *found = findSongInList(*head, name);
            if (found) printSong(1, &found->song);
            else puts("未找到歌曲！");
            break;
        }
        case 5: displayAllSongs(*head); break;
        case 6:
            sortSongsByName(head);
            puts(*head ? "已按名称排序！" : "歌曲列表为空！");
            break;
        default: puts("无效的选择，请重新输入！");
        }
    }
}

static void manageQueue(ListNode *head, Queue *queue)
{
    char name[MAX_NAME_LEN];
    for (;;) {
        showQueueMenu();
        switch (readChoice()) {
        case -1:
        case 0: return;
        case 1: {
            if (!readField("要加入队列的歌曲名称：", name, sizeof name, 0)) return;
            ListNode *found = findSongInList(head, name);
            if (!found) puts("未找到歌曲，请先在歌曲管理中添加。");
            else puts(enqueue(queue, found->song) ? "已加入播放队列！" : "入队失败，内存不足。");
            break;
        }
        case 2: displayQueue(queue); break;
        case 3:
            clearQueue(queue);
            puts("播放队列已清空！");
            break;
        case 4:
            if (queue->size < 2) puts("队列不足两首，无需打乱。");
            else puts(shuffleQueue(queue) ? "播放队列已随机打乱！" : "内存不足，队列保持原样。");
            break;
        default: puts("无效的选择，请重新输入！");
        }
    }
}

/* 先写历史，再由调用者出队。分配失败时不会丢失待播歌曲。 */
static int playSong(const Song *song, Stack *history)
{
    if (!push(history, *song)) {
        puts("内存不足，无法记录历史，本次未播放。");
        return 0;
    }
    printf("%s%s | %s | %s\n", "正在播放：", song->name, song->artist, song->album);
    puts("播放完成！");
    return 1;
}

int main(void)
{
#ifdef _WIN32
    /* 同时支持 UTF-8 和课程示例的 GBK 编译方式，退出时恢复原控制台。 */
    UINT oldInput = GetConsoleCP();
    UINT oldOutput = GetConsoleOutputCP();
    UINT encoding = sizeof("中") == 4 ? CP_UTF8 : 936;
    if (oldInput) SetConsoleCP(encoding);
    if (oldOutput) SetConsoleOutputCP(encoding);
#endif
    ListNode *songs = NULL;
    Queue queue;
    Stack history;
    initQueue(&queue);
    initStack(&history);
    srand((unsigned)time(NULL));
    int running = 1;
    puts("欢迎使用音乐播放器！");
    while (running && !feof(stdin) && !ferror(stdin)) {
        showMainMenu();
        switch (readChoice()) {
        case -1:
        case 0: running = 0; break;
        case 1: manageSongs(&songs); break;
        case 2: manageQueue(songs, &queue); break;
        case 3: displayStack(&history); break;
        case 4:
            if (!queue.front) puts("播放队列为空！");
            else if (playSong(&queue.front->song, &history)) {
                Song played;
                dequeue(&queue, &played);
            }
            break;
        case 5: {
            const Song *song = getRandomSong(songs);
            if (song) playSong(song, &history);
            else puts("歌曲列表为空！");
            break;
        }
        default: puts("无效的选择，请重新输入！");
        }
    }
    clearList(&songs);
    clearQueue(&queue);
    clearStack(&history);
    puts("感谢使用，再见！");
#ifdef _WIN32
    fflush(stdout);
    if (oldInput) SetConsoleCP(oldInput);
    if (oldOutput) SetConsoleOutputCP(oldOutput);
#endif
    return 0;
}
