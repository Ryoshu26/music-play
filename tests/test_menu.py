"""从标准输入驱动真实菜单。参数为 UTF-8 编译的程序路径。"""
from pathlib import Path
import subprocess
import sys


def run(*lines):
    data = "\n".join(lines) + "\n"
    result = subprocess.run(
        [str(Path(sys.argv[1]).resolve())],
        input=data, encoding="utf-8", capture_output=True, timeout=5, check=True
    )
    assert "感谢使用，再见！" in result.stdout
    return result.stdout


empty = run("x", "10", "3", "4", "5", "2", "1", "不存在", "0", "0")
assert empty.count("无效的选择") == 2
for msg in ["播放历史为空", "播放队列为空", "歌曲列表为空", "未找到歌曲"]:
    assert msg in empty

songs = ("1", "1", "B", "小周", "晨光", "1", "A Song", "合唱 组", "春日")
edited = run(*songs, "3", "B", "", "小林", "", "4", "B", "6", "5",
             "2", "B", "4", "B", "0", "0")
assert "1. B | 小林 | 晨光" in edited
assert "1. A Song | 合唱 组 | 春日\n2. B | 小林 | 晨光" in edited
assert "删除成功" in edited and "未找到歌曲" in edited

played = run(*songs, "0", "2", "1", "B", "1", "A Song", "0",
             "4", "4", "4", "3", "3", "0")
assert played.index("正在播放：B") < played.index("正在播放：A Song")
assert "播放队列为空" in played
assert played.count("1. A Song | 合唱 组 | 春日\n2. B | 小周 | 晨光") == 2

random_play = run(*songs, "0", "2", "1", "B", "0", "1", "2", "B", "0",
                  "5", "2", "2", "3", "2", "0", "3", "0")
assert "正在播放：A Song" in random_play and "1. B | 小周 | 晨光" in random_play
assert "播放队列已清空" in random_play and "播放队列为空" in random_play
assert "播放历史（共 1 首" in random_play

long_input = run("1", "1", "  ", "长" * 34, "a" * 99, "歌手", "专辑", "5", "0", "0")
assert "输入不能为空" in long_input and "输入过长" in long_input
assert "a" * 99 + " | 歌手 | 专辑" in long_input
assert "添加成功" not in run("1", "1", "只有歌名")
print("PASS: 6 menu scenarios")
