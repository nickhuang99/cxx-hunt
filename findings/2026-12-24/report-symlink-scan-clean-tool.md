<!-- doc-class: normative -->
# 报告 · 越过 40 hop 上限的 symlink 扫描/清理工具（2026-12-24）

## 一、问题（操作员 12-24 邮件）
1) 把一目录下所有 symlink 删掉（实际目的性任务）。
2) 递归检查所有 symlink 是否正确、有无 circular，且不被内核 40 hop ELOOP 上限挡住：
   能不能发现长度 >40 的环？超 40 的环创建是否合法？怎么发现和清理？

## 二、先答合法性问题（man 2 symlink）
- `symlink(2)` 只解析 **linkpath**（新 link 所在路径）的前缀：其 ERRORS 里 ELOOP =
  "Too many symbolic links were encountered in resolving linkpath."
  **target 是任意字符串，创建时完全不解析** → 长度 40+ 的环（甚至指向自己的环）创建时合法、不会被制止。
- 读取时 `man 7 path_resolution`：解析一条路径最多跟 40 个 symlink（MAXSYMLINKS），超了返回 ELOOP。
  所以"创建合法但内核读写一律 ELOOP"是现实存在的情形：阴差阳错（多个 link 互相改指）即可产生。
- 结论：不能靠"超过 40 = 非法"去删；要自己解析 link 链才能区分 cyclic 与 dangling。

## 三、社区做法（Google 调研）
- `find -xtype l`：列出"解析后不是链接"的条目（= dangling 或 ELOOP）。实测在本工具 255 链接的树上：
  它只打印 1 条 `./dangling`，同时 stderr 喷 172 条 `Too many levels of symbolic links` 而不把名字列出来
  → 对 >40 hop 的环/长链只能报 ELOOP，分不清 cyclic 与"合法长链"。
- `readlink -f`：GNU coreutils 自己实现（用户态）逐跳解析，能越过 40 上限（实测 w100 链→good/f.txt rc=0）；
  遇环 rc=1 但只给退出码，不说是谁、环在哪。`symlinks` 工具本机未安装。
- 一般做法（论坛/文章）：`find . -type l -exec test -e {} \; -print`、`-xtype l -delete` 只处理 dangling；
  环靠 rm 单个 link 解。没有现成的"扫描+分类+清理并且不受 40 hop 限制"的 C++ 示例。

## 四、做的工具（C++23 std::filesystem，零依赖）
`symlink_tool.cpp`（约 100 行，2 个命令）：
  symlink_tool scan  DIR   -> 每个 symlink 一行： ok / dangling:<target> / cyclic，末尾计数，有 cyclic 则退出码 1
  symlink_tool clean DIR   -> 先按现状分类输出，再逐个 fs::remove（只删 link 本身，不跟目标）
关键点：
1) 遍历用 `recursive_directory_iterator(dir, directory_options::none)`：目录 symlink 只列不进入 → 遍历本身永不循环。
2) **不用 stat/status 去解析链**（那会受内核 40 hop 限制）：用 `symlink_status`(lstat) 看是否 symlink，
   用 `read_symlink` 读 link 文本，用户态逐跳解析；visited 集合（lexically_normal 绝对值）+ hops 上限 10000 判环。
   → 40、60、100 跳的链/环都能精确分类，不会被 ELOOP 糊成一类。
3) 两遍：先全部分类，再统一删除。第一版边分类边删，把链上游删掉后剩下的链被误分类成 dangling
   （实测 total 255: ok 4, dangling 248, cyclic 3 → 改成两遍后 ok 147, dangling 1, cyclic 107）。

## 五、实测（GCC 16.2 -std=c++23 -O2 -Wall -Wextra -pedantic，ext4 /tmp）
构造树：ok_link、dir_link、dangling、loop_a/loop_b（2 环）、c1..c45→good/f.txt（45 跳合法链）、
y1..y45 环（45 跳环）、z1..z60 环（60 跳环）、w1..w100→good/f.txt（100 跳合法链）…… 共 255 个 symlink。
- 内核视角：`stat -L w40` rc=0；`stat -L w41` / w100 / c41 / z1 / y1 → ELOOP（rc=1）。
- 工具：`scan` → total 255: ok 147, dangling 1, cyclic 107，rc=1（区分出 45/60 环 107 条，100 跳合法链判 ok）。
- `clean` → 两遍后同计数；删后只剩 good/ 与 good/f.txt，`scan` 再跑 total 0 rc=0。
- 对照 find -xtype l：只报 1 条 dangling，172 条 stderr ELOOP 无名字；readlink -f 对 w100 成功但 z1 只给 rc=1。

## 六、怎么落实到 cppreference 例子
- 已在 cpp/filesystem/directory_options 加第二个 Example（revid 192678，2026-12-24T02:32:35Z）：
  "remove only the symbolic links in a tree (keeps targets)" —— 用 directory_options::none 遍历 + is_symlink + fs::remove，
  并注明遍历顺序不受 directory_options 控制、要排序得自己 std::sort。
- 本工具是该例子的深入版（多出 cyclic 检测 + 绕过 40 hop 的用户态解析 + 两遍分类再删）；
  在页面上做成完整 ~100 行例子会偏长，建议保持页面例子为"清理"，工具的 cyclic 判定思路以文字 note 补充（待操作员定）。

## 七、按操作员意见精简：例子缩到 29 行，已提交 cpp/filesystem/read_symlink（revid 192681）
操作员指出：例子不该 100 行，创建过程用 for 循环两句就够（L0->L1->...->L99->L0），
搜索/排序/删除其实几行就完。于是把"超过 40 hop 的环怎么发现"做成 29 行小例子：
- 建 100 链的环：`for (int i = 0; i < 100; ++i) fs::create_symlink("L"+std::to_string((i+1)%100), dir/("L"+std::to_string(i)));`
- `fs::exists(dir/"L0", ec)` → 0，ec.message() = "Too many levels of symbolic links"（内核 40 跳上限）
- 手动逐跳：`p = p.parent_path() / fs::read_symlink(p);`（read_symlink 只读 link 文本不解析）
  直到回到 L0 → "cycle length: 100 links"
- `fs::remove_all(dir)` 删的是 link 自身，不跟目标。
实测 GCC 16.2 -std=c++23 -O2 -Wall -Wextra -pedantic 通过，clang-17.0.6 同样通过，输出一致；
cppreference cpp/filesystem/read_symlink revid 192681（2026-12-24T03:01:17Z）新增为第二 Example，
parse 渲染完整（页面里 pre count=4 = 两例的 code 与 output）。
