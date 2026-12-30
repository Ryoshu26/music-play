/* 单文件作业直接引入源码，重命名菜单入口，测试使用同一份实现。 */
#include <assert.h>
#define main musicPlayerMain
#include "../music-play/music_player.c"
#undef main

int main(void)
{
    Song a = {"A", "Artist 1", "Album A"};
    Song b = {"B", "Artist 2", "Album B"};
    Song c = {"C", "Artist 3", "Album C"};
    Song out;
    ListNode *list = NULL;
    Queue q;
    Stack history;
    initQueue(&q);
    initStack(&history);
    assert(!getRandomSong(list));
    assert(!deleteSongFromList(&list, "A"));
    assert(!findSongInList(NULL, "A"));
    sortSongsByName(&list);
    assert(addSongToList(&list, c));
    assert(addSongToList(&list, b));
    assert(addSongToList(&list, a));
    assert(getListLength(list) == 3);
    assert(!findSongInList(list, "D"));
    sortSongsByName(&list);
    assert(strcmp(list->song.name, "A") == 0);
    assert(strcmp(list->next->song.name, "B") == 0);
    assert(strcmp(list->next->next->song.name, "C") == 0);
    assert(!dequeue(&q, &out) && !pop(&history, &out));
    assert(enqueue(&q, findSongInList(list, "B")->song));
    assert(!shuffleQueue(&q));
    assert(enqueue(&q, a));
    assert(deleteSongFromList(&list, "B"));
    assert(deleteSongFromList(&list, "C"));
    assert(strcmp(getRandomSong(list)->name, "A") == 0);
    assert(deleteSongFromList(&list, "A") && !list);
    assert(dequeue(&q, &out) && strcmp(out.name, "B") == 0);
    assert(push(&history, out));
    assert(dequeue(&q, &out) && strcmp(out.name, "A") == 0);
    assert(push(&history, out));
    assert(!q.front && !q.rear && q.size == 0);
    displayStack(&history);
    assert(history.size == 2);
    assert(pop(&history, &out) && strcmp(out.name, "A") == 0);
    assert(pop(&history, &out) && strcmp(out.name, "B") == 0);
    assert(!history.top && history.size == 0);
    for (int i = 0; i < 100; ++i) {
        assert(enqueue(&q, a) && enqueue(&q, b) && enqueue(&q, c));
        assert(shuffleQueue(&q) && q.size == 3 && !q.rear->next);
        int seen[3] = {0};
        while (dequeue(&q, &out)) {
            int id = out.name[0] - 'A';
            assert(id >= 0 && id < 3);
            ++seen[id];
        }
        assert(seen[0] == 1 && seen[1] == 1 && seen[2] == 1);
    }
    assert(addSongToList(&list, a) && enqueue(&q, b) && push(&history, c));
    clearList(&list);
    clearQueue(&q);
    clearStack(&history);
    assert(!list && !q.front && !q.rear && !q.size && !history.top && !history.size);
    puts("PASS: list, queue, stack, random, shuffle x 100, cleanup");
    return 0;
}
