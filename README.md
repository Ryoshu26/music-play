# 3 种数据结构管理歌曲

这个 C 语言控制台程序可以管理曲库、安排播放顺序、查看播放历史。播放时在终端显示歌名、歌手和专辑，并写入历史记录。程序不读取音频文件，退出时释放全部节点，本次数据随之清空。

## 编译运行

在仓库根目录执行。程序只有一个源文件 [music_player.c](music-play/music_player.c)，使用 C11 标准库。Windows 下会临时调整控制台编码，正常退出后恢复。

**Windows · MinGW GCC**（按课程示例使用 GBK）

```powershell
gcc -std=c11 -Wall -Wextra music-play/music_player.c -o music_player.exe -fexec-charset=GBK
.\music_player.exe
```

**Windows · Visual Studio 开发者命令提示符**（UTF-8）

```bat
cl /nologo /utf-8 /std:c11 /TC music-play\music_player.c /Fe:music_player.exe
music_player.exe
```

**Linux 或 macOS**（UTF-8）

```sh
cc -std=c11 -Wall -Wextra -pedantic music-play/music_player.c -o music_player
./music_player
```

## 1 分钟演示

1. 主菜单输入 `1` 进入歌曲管理，再输入 `1`。依次录入歌名“晨光”、歌手“小林”、专辑“春日”。再添加一首“晚风”，输入 `0` 返回。
2. 输入 `2` 进入队列管理。用 `1` 分别加入“晚风”和“晨光”，用 `2` 查看顺序，再输入 `0` 返回。
3. 连续两次输入 `4`，依次播放“晚风”和“晨光”。输入 `3` 查看历史，第一条应是“晨光”。
4. 队列已空，输入 `5` 仍可从曲库随机播放。再输入 `3`，历史增加一条。输入 `0` 退出。

## 菜单与数据结构

| 主菜单 | 操作 | 数据处理 |
| --- | --- | --- |
| 1 歌曲管理 | 1 添加、2 删除、3 修改、4 查询、5 显示、6 排序 | 单链表尾插，按歌名查找，冒泡排序仅交换歌曲数据 |
| 2 播放队列 | 1 加入、2 查看、3 清空、4 打乱 | 链式队列，队尾入队，队首出队。打乱时交换节点中的歌曲 |
| 3 播放历史 | 查看最近播放的歌曲 | 链栈从栈顶向下遍历，查看后保留记录 |
| 4 队列播放 | 播放队首的一首歌 | 成功写入历史后出队 |
| 5 随机播放 | 从曲库选一首歌并记录 | 不改变待播队列，允许重复选中 |
| 0 返回或退出 | 在子菜单返回，在主菜单退出 | 退出前清空链表、队列和栈 |

- 歌名、歌手、专辑各最多 99 字节，允许内部空格。新增时三项都要填写，修改时直接回车保留该项。
- 歌名区分大小写，匹配同名歌曲时处理第一首。排序使用 `strcmp` 按编码字节比较，中文不按拼音排序。
- 队列和历史保存歌曲副本。曲库中修改或删除歌曲后，已排队的条目和历史记录保留原信息。

## 自动测试

在仓库根目录运行。下面两项测试使用 UTF-8。Windows 的 GCC 命令请保留默认 UTF-8 编码，运行时把可执行文件路径改为 `.\test_player.exe` 和 `.\music_player.exe`。

```sh
gcc -std=c11 -Wall -Wextra tests/test_player.c -o test_player
./test_player
gcc -std=c11 -Wall -Wextra music-play/music_player.c -o music_player
python tests/test_menu.py ./music_player
```

[结构测试](tests/test_player.c) 检查首、中、尾节点删除，排序、出入队、栈顺序、100 轮随机打乱和清空操作。[菜单测试](tests/test_menu.py) 用 Python 3 驱动程序，覆盖中文录入、空队列、非法选择、修改、播放历史、超长输入和输入中断。
