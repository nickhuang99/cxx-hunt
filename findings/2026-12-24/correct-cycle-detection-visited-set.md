<!-- doc-class: normative -->
# 更正 · 检测环不能"假设会回到起点"，要用 visited 集合（2026-12-24）

## 一、操作员的批评（成立）
上一版 read_symlink 例子（revid 192681）是用 `while (p.filename() != "L0")` 结束循环的，
即**预先知道**这是建好的环、且恰好回到 L0。若事先不知道，这代码不成立：
- 一条 100 跳的**链**（最后落到普通文件）同样会 ELOOP，不一定是环；不知道环怎么知道停下来？
- 操作员："你还要用一个 map/vector 去存着它，才知道它是一个环、环有多长"。

## 二、修正（已提交：cpp/filesystem/read_symlink revid 192684，2026-12-24T03:15:50Z）
逐跳走，用 `std::unordered_set<std::string> seen` 记录已访问的 link 绝对路径：
- 若下一个 link 已在 seen 中 → 是环，`seen.size()` 即环长（100）；
- 若走到非 symlink（普通文件）→ 是链，输出解析结果（50）；
- 另外造一条 50 跳**非环**的链 F0→file.txt←F1←…←F49 作为对照，证明 visited 集合确实区分"环"和"长链"。
输出：
    L0: cycle after 100 links
    F49: resolves to file.txt after 50 links
    exists(L0): 0 (Too many levels of symbolic links)
（代码约 44 行；`exists(L0, ec)` 仍显示内核 40 跳上限返回 ELOOP。）

## 三、实测
GCC 16.2 -std=c++23 -O2 -Wall -Wextra -pedantic 通过，输出如上；clang-17.0.6 同样通过、输出一致。
`action=parse` 复核 revid 192684 渲染完整（示例 pre 4 块：两例 code+output）。
注意：`#include <fstream>` 不能少（std::ofstream 只被 head 声明，不 include 会报 incomplete type）。
