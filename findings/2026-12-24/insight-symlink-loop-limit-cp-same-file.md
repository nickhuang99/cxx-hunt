<!-- doc-class: normative -->
# 心得 · symlink 环、跳数上限与 cp 的 "same file"（2026-12-24，读 man/内核文档后最小实测）

## 一、问题（操作员邮件）
1) 文件 a，symlink lnk→a，`cp a lnk` 会报"自己拷贝自己"吗，还是识别出同一个文件？
2) 三重：A←link1←link2，`cp A link2` 会怎样？能跳多少级，256 级行不行？
3) circular link 对删除/follow 有没有问题？

## 二、文档依据（先读文档，不是盲试）
- man 1 cp / GNU info cp：
  "cp generally refuses to copy a file onto itself"；
  "When copying to a symbolic link, cp follows the link only when it refers to an existing regular file"；
  对悬空目标 symlink 默认拒绝，POSIXLY_CORRECT 才穿透。
- man 7 path_resolution：
  "the maximum number of symbolic links that will be followed while resolving a pathname is 40"；
  2.6.18 之前 recursion depth 5 → 2.6.18 提到 8 → 4.2 去掉递归栈、只留 40 跳总数；超限返回 ELOOP。
- Linux kernel Documentation/filesystems/path-lookup.html：MAXSYMLINKS=40，两个理由：防环 + 防深层 symlink 的 CPU/DoS 放大。
- man 2 open：O_NOFOLLOW 只作用于最后一段；openat2(2) RESOLVE_NO_SYMLINKS 对整条路径禁 symlink。
- man 7 symlink：rm(1) 永不跟随 symlink，只删 link 自身；man 1 find 要求检测环并诊断。
- POSIX 下限：/usr/include/x86_64-linux-gnu/bits/posix1_lim.h `_POSIX_SYMLOOP_MAX = 8`。Linux 实际 40。
- C++ 标准 [fs.op.remove]/1 Note 1 同义：symlink 删自身不删目标。

## 三、实测（Linux 5.15.0-185，cat 等，不碰系统目录）
- `cp a lnk` → `cp: 'a' and 'lnk' are the same file`，rc=1（先解析 symlink，按 inode 判同）。
- `lnk→link1→a` 的 link2：`cp a link2` 同报 same file；目录版 `cp -r Adir dlink2` →
  `cp: cannot copy a directory, 'Adir', into itself, 'dlink2/Adir'`。
- `cp lnk out`（默认跟）得到普通文件 out；`cp -P lnk out2` 得 symlink out2→a。
- `cp a dang`（dang→不存在的 nowhere）默认拒绝 `not writing through dangling symlink`；
  `POSIXLY_CORRECT=1 cp a dang` 穿透创建 nowhere，rc=0。
- 链长：c1→a, c2→c1, …；`stat -L c40` 成功（6 字节）；`stat -L c41` → `Too many levels of symbolic links`。
  h40 成功、h41 失败 → 正好 40 跳（ELOOP）。
- loop1→loop2→loop1：`stat -L loop1` / `cat loop1` → ELOOP，不卡死；`unlink loop1; unlink loop2` 解开。
- 上一轮目录侧实测：recursive_directory_iterator + follow_directory_symlink 遇 d/loop→d 会无限深入（自己防）。

## 四、结论
1) cp 到 symlink：解析后比 inode → 认得出同一文件，报 same file，不会拷到自己头上；悬空 symlink 默认拒绝、POSIXLY_CORRECT 才写。
2) 多重 symlink：链几跳都归到同一目标 inode，同样 same file。
3) 跳数上限是内核边界：Linux 40、超则 ELOOP；POSIX ≥8；各 OS 不同（Windows reparse point 亦有上限，未逐字核官方文档，仅提示）。
4) 删除/rename 不跟 symlink；stat 跟、lstat 不跟；open 的 O_NOFOLLOW 只管最后一段，openat2 的 RESOLVE_NO_SYMLINKS 管全路径。
5) 环靠 40 跳上限兜底，rm/unlink 删 link 自身即可解环。
