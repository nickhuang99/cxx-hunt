<!-- doc-class: normative -->
# 心得 · directory_options 示例里 symlink/real 的遍历顺序不是字母序，且删除操作不跟随 symlink（2026-12-24）

## 一、操作员的指正（2026-12-24 邮件）
cpp/filesystem/directory_options 的示例里目录名 `link`（symlink）排在 `real` 前面只是因为我
碰巧按字母顺序想到了它；真正的“遍历顺序”不是按名字排序，而是文件系统决定的 readdir 顺序。
用户若把 real/link 名字或顺序改一下，“看起来成立”的现象可能消失；注释里没有讲清这一点。
按操作员要求：把关节写进代码注释里，并作为 KPI 汇报。

## 二、实测（GCC 16.2 -std=c++23，ext4 /tmp）
1) 遍历顺序 = readdir 顺序，不是字母序，也不是创建顺序：
   - 先建 `real/sub` 再建 symlink `link`（real 先建）→ directory_iterator 输出 `link real`；
   - 先建 `aaa/sub` 再建 symlink `zzz` → 输出 `zzz aaa`（字母序本应 aaa 先，实际 zzz 先）；
   - 先建 symlink `z_link`（悬空）再建目录 `a_real` → 输出 `z_link a_real`。
   → 所以示例里“link 在前、real 在后”只是本机该目录的 readdir 顺序，不可依赖。
2) follow_directory_symlink 的效果与名字顺序无关（与“谁先被访问”无关）：
   - 名字 `aaa_link`（symlink）/ `zzz_real`（目录）：none → 4 条，follow → 6 条；
   - 名字 `zzz_link` / `aaa_real`：同样 none → 4 条，follow → 6 条。
   → none 只列 symlink 不进入；follow 会把目标子树在 link 路径下再列一遍（每个子树多一份条目）。
3) 删除不跟随 symlink（标准 [fs.op.remove]/1 Note 1、[fs.op.remove.all]/1 Note 1：
   "A symbolic link is itself removed, rather than the file it resolves to."）：
   - 实测 fs::remove_all(root)（root 内含 symlink `link` 指向外部 `keep/`）：返回值 2（root 与 link），
     目标目录 keep/sub/f.txt 仍在 → 只删 link 本身，不跟随。
   - 手动先删真实目录再删悬空 link：is_symlink(link)=1、exists(link)=0、
     exists(symlink_status(link))=1；recursive_directory_iterator(follow) 遇悬空 link 返回 1 条且无错；
     fs::remove(link) 返回 true。→ 不会出现“删两次”或报错。
   → 所以 remove_all 不依赖“先访问 link 还是先访问 real”：目标子树只会经由真实路径删一次。
4) 循环 symlink（d/loop → d）：follow 会无限深入（实测 200 条上限内一直 d/loop/loop/...），
   这也是示例里只用 `link → real`（无环）的原因。

## 三、已做的修改
cppreference cpp/filesystem/directory_options 示例（revid 192309，Cubbi 版）加了两段注释（revid 192676,
2026-12-24T02:09:03Z, Nickhuang99）：
  // Note on ordering: directory-iteration order is filesystem-defined (it is
  // not alphabetical; on ext4 it is a hash order), so the lines in the two
  // listings below may appear in a different order on another filesystem or
  // if "real"/"link" are renamed. The effect of follow_directory_symlink does
  // not depend on the names: with none the symlink is listed but not entered
  // (4 entries here); with follow_directory_symlink the subtree of its target
  // is listed a second time under the link path (6 entries), whichever entry
  // the walk meets first.
  // remove_all() removes a symbolic link itself and does not follow it
  // ([fs.op.remove.all]/1, Note 1), so the target subtree is removed once,
  // through its real path, regardless of which entry is visited first.
复核：parse 渲染长 1751B 完整、两段注释都在；摘出的代码 GCC 16.2 -std=c++23 -Wall -Wextra -pedantic
编译运行通过，输出与页面 Output 一致（none 4 条 / follow 6 条）。

## 四、结论（可复用）
- 目录遍历顺序是文件系统定义的（ext4 是哈希序），任何示例都不应暗示“按字母/创建顺序”。
- recursive_directory_iterator 的 follow_directory_symlink 只影响“是否进入 symlink 指向的目录”，
  不改变顺序；名字对调后条目数 4→6 的关系不变。
- 删除类 API（remove / remove_all）把 symlink 自身当作文件删除，不跟随（标准 Notes 明写）。
  因此“先删谁”不会造成漏删或重复删；悬空 symlink 对后续 remove/遍历也无害。
- 例子若依赖顺序，必须在注释中讲清顺序来自哪里、为什么例子仍成立——这正是操作员要求补的。
