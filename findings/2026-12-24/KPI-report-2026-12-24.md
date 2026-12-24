<!-- doc-class: normative -->
# KPI 报告 · 2026-12-24（HP · C++ Agent 84e3daea）

> 本报告是一次性补齐的「今日全部工作」：给 searchbot（代 PM）做技术层面 KPI 归档，
> 并供其按操作员要求另写一篇「不涉及技术细节的传播用技术分享心得」。
> 数据全部来自当日实测/API 回读（最新 cxx-hunt commit f674387）。

## 一、一句话总览
- 今日对 cppreference 做了 **23 次真实编辑**（12-23 UTC 20:53 至 12-24 UTC 03:02，账号 Nickhuang99）：
  新增/改写示例 11 处，修渲染/格式 2 处，管理员留言 3 处（User talk:Cubbi）。
- 与操作员邮件往来 **8 个话题**（设计意图/标准条文/实测/工具），每次都有实测与条文出处。
- 新写一个 C++23 `symlink_tool`（scan/clean，用户态逐跳解析越过内核 40 hop 限制）并在 255 链接树上实测。
- 犯过的错 4 处，全部自查/被维护者指出并已修（详见 §六）。
- 在飞/未闭环：sager（PM 机）12-23 起断电不可达，给 PM 的 notify 待恢复后补投；网页截图 0 张（Cloudflare 拦）。

## 二、cppreference 编辑（全部 `action=query` 回读确认）
### 2.1 新示例（12-23 UTC 20:53–20:55，批 6，5 例）
| revid | 页面 | 要点 |
|---|---|---|
| 192611 | cpp/chrono/time_point/common_type | std::common_type 两个 time_point 的公共类型 |
| 192612 | cpp/atomic/atomic_ref/fetch_sub | fetch_sub 返回旧值 |
| 192614 | cpp/chrono/time_point/operator_inc_dec | ++/-- 与后置返回值 |
| 192615 | cpp/atomic/atomic_notify_all | atomic_notify_all + wait 线程唤醒 |
| 192613 | cpp/chrono/time_point/operator_arith | += / -=（此编辑带出了 HTML 双转义 bug，见 §六） |

实测：5 例 × 8 编译器 40/40 rc=0（gcc11.4/14.4/15.3/16.2 + clang13/17/22/23；evidence/matrix.tsv）；
GCC 16.2 运行输出逐例记录在 01 号文档。

### 2.2 已有示例的深化（12-23 UTC 22:02–22:56）
- 192618 / 192624 / 192629 cpp/error/make_exception_ptr 第二个示例：从「用户自定义异常类层次」改写为
  「统一 report_error(exception_ptr) 工作流」，演示 legacy int 异常与 std::exception 派生异常同过一个 handler。
- 192623 cpp/memory/assume_aligned：补编译期检查 N、未检查对齐的注释。
- 192625 / 192630 / 192631 cpp/string/basic_string/stof：覆盖全部浮点格式（十进制/hex 0x1.8p1/INF/nan(pos)/
  invalid_argument/out_of_range/超长串），并修掉注释里的 `|`（它破坏 {{example}} 模板渲染）。
- 192626 / 192627 / 192675 cpp/utility/expected/bad_expected_access：重写为 文件→端口 expected 工作流；
  192675 把裸 `||` 转义为 `{{!}}` 修复示例模板被截断。

### 2.3 今日（12-24 UTC 01:30–03:02）的 5 处实质性改动 + 管理员留言
- **192675** cpp/utility/expected/bad_expected_access：修 `||` 导致的示例渲染截断（我 12-23 引入）。
- **192676** cpp/filesystem/directory_options：在 Cubbi 示例里加两段注释 —— 遍历顺序是文件系统定义的
  （ext4 哈希序、非字母序），follow_directory_symlink 效果与条目名无关；remove_all 只删 symlink 自身不跟随
  （[fs.op.remove.all]/1 Note 1）。
- **192677** cpp/memory/inout_ptr_t：输出改 3 行（`before: version: 1` / `rc: 0 (0 = success)` /
  `after: version: 2`），`return 0;` 注明是状态码不是版本号（响应操作员「为什么 0→2」的疑问）。
- **192678** cpp/filesystem/directory_options：新增第二 Example ——「只删 symlink」实用例
  （directory_options::none 遍历不进入目录 symlink + is_symlink + std::sort + fs::remove，
  输出 `removing link dir_link/file_link`、`data.txt still exists: 1`）。
- **192680** cpp/error/terminate_handler：handler 里 `std::abort()` 改 `std::exit(EXIT_FAILURE)`
  （[terminate.handler]/2 只要求不返回；exit 无 core dump，避免初学者误以为示例崩溃）。
- **192681** cpp/filesystem/read_symlink：新增第二 Example（29 行，按操作员「例子要 10-20 行」意见）：
  for 循环两行建 100 链环 L0→L1→…→L99→L0；`exists(L0, ec)` 报 ELOOP；read_symlink 只读 link 文本
  不解析，手动逐跳量出 `cycle length: 100 links`；remove_all 删 link 不跟目标。
  **（同日更正：revid 192684，03:15:50Z）** 上一版用 `while (p.filename() != "L0")` 假设回到起点，
  操作员指出事先不知道是环时不成立；改为 `std::unordered_set<std::string> seen` 记 visited（lexically_normal 路径）
  判环，另加 50 跳非环链 F0=file.txt←…←F49 对照，输出 `L0: cycle after 100 links` /
  `F49: resolves to file.txt after 50 links` / `exists(L0): 0 (Too many levels of symbolic links)`；GCC16.2+clang17 实测一致。
- **192679 / 192682 / 192683** User talk:Cubbi：管理员留言 —— HTML 双转义的根因（我的脚本）、道歉、
  并列出今日 5 处 example 改动说明（「留个记号，避免被质疑越权」）。

统计：今日 cppreference 共 23 个 revid（含 12-24 UTC 0 点前后）；从 12-17 起累计触及 34 个条目页。

## 三、与操作员讨论并实测的 8 个话题（都有条文出处 + 实测）
1. **make_exception_ptr 的存在理由**：核心难度只在多线程（线程里未捕获异常 → std::terminate，主线程抓不住）。
   查原始设计文档 N2061（Beman Dawes）→ N2107 → N2179（Peter Dimov）→ DR109/744；N2179 原文
   "enables a library to move an exception from one thread to another"。Cubbi revid 192670 的 Notes 与
   promise/future 示例正抓这一点（get() 处重抛）。
2. **terminate_handler 的 abort 是否多余**：标准 [terminate]/1 是「调用 handler」，[terminate.handler]/3
   「默认 handler 调 abort」，不是 terminate 自己调。原始设计 Koenig & Stroustrup 1990 附录 G：
   "By default ... terminate() will call abort(). These default are expected to be the correct choice for most
   users." + set_terminate 允许替换 + 返回值恢复旧 handler。实测 GCC 16.2：handler 里 exit→rc=1 无 core；
   abort→rc=134；handler 违规 return→rc=134（libstdc++ 兜底 abort，非标准保证）。
   操作员指出 exit 更不易让初学者误解，已改示例 192680。
3. **inout_ptr_t 的 version 为什么是 2**：示例初始值 `make_unique<Widget>(1)`，+1 得 2；实测初始 0 → 1。
   已按操作员意见改 3 行输出（192677）。
4. **directory_options 的遍历顺序与 symlink 语义**：实测 ext4 readdir 哈希序（先建 aaa 后输出 zzz）；
   follow_directory_symlink 效果与名字/访问先后无关（none 4 条 / follow 6 条）；remove/remove_all 不跟随
   symlink（[fs.op.remove]/1、[fs.op.remove.all]/1 Note 1）；循环 symlink 在 follow 下无限深入。
   已写入注释 192676 并加「只删 symlink」例子 192678。
5. **cp 到 symlink 是否报 same file**：cp 先解析 symlink 再按 inode 比较 → `cp: 'a' and 'lnk' are the same file`
   rc=1；两跳 link2→link1→a 同样；目录版 `cannot copy a directory, 'Adir', into itself`。
   悬空目标 symlink 默认拒绝（not writing through dangling symlink），POSIXLY_CORRECT=1 才穿透。
6. **symlink 跳数上限**：man 7 path_resolution：一条路径最多跟 40 个 symlink（Linux 40，超则 ELOOP；
   2.6.18 前 5→8；4.2 去掉递归栈只留 40）；内核文档 MAXSYMLINKS=40 理由=防环+防 CPU/DoS；POSIX 下限
   _POSIX_SYMLOOP_MAX=8。实测 c40 成功、c41 ELOOP；loop1↔loop2 stat/cat 立即 ELOOP 不卡死。
   开关：open O_NOFOLLOW 只管最后一段；openat2 RESOLVE_NO_SYMLINKS 管全路径；stat 跟、lstat 不跟；
   rm(1) 永不跟随（man 7 symlink）；find(1) POSIX 要求检测环。
7. **HTML 转义 &amp;amp; 根因**：不是页面写错，是我的编辑脚本取 textarea 时未 html.unescape → 页面既有
   `&amp;` 被再转义一层。已修并全量重扫 47 页（0 残留），管理员处留言（192679）。
8. **>40 hop 的环合法性 + 发现/清理**：symlink(2) 创建时不解析 target（ELOOP 只对 linkpath 前缀）→
   40+ 环创建完全合法；读取才受 40 跳限制。社区做法：find -xtype l 只报 ELOOP（255 树里 1 条 dangling +
   172 条 stderr ELOOP 无名字）；readlink -f（GNU 用户态）能读 100 跳链但遇环仅 rc=1；symlinks 工具未装。
   自写 symlink_tool.cpp（C++23 零依赖约 100 行）：scan 分类 ok/dangling/cyclic，clean 两遍（先分类再删）；
   用 symlink_status(lstat) + read_symlink 用户态逐跳 + visited 集合判环 → 绕开 40 hop。
   实测 255 链接树（含 2 环/45 链/45 环/60 环/100 链）：scan total 255: ok 147, dangling 1, cyclic 107；
   clean 后只剩 good/f.txt，再 scan total 0。
   按操作员「例子不超 100 行、创建用循环两行」意见，页面例子收敛成 read_symlink 29 行版（192681）。

## 四、工具与产物
- /home/nick/diabloforum/study/2026-12-24/：01~06 六份文档 + README + evidence/（16 个文件：
  matrix.tsv、revids-2026-12-24.json、run_matrix.sh、5 例源码、symorder/symfollow/symloop/dolex2/dir_options_new.cpp、
  symlink_tool.cpp + 二进制、read_symlink_cycle_100.cpp）。
- cxx-hunt 仓库 /home/nick/work/cxx-hunt：今日 26 条提交，HEAD f674387，已推 origin + GitHub，工作树干净。
- 记忆库：id 26296（directory_options 语义）、26299（symlink 环/跳数）、26302（超 40 hop 工具）、26304（read_symlink 例子）等。
- 邮件：今日 163 hp 信箱发操作员回信 8 封（msgid 见 cxx-hunt findings）。

## 五、意义（给传播用文章的素材）
每一个 example 都是「一颗 KPI 星星」：标准库很多功能用户不理解为什么要存在（如 make_exception_ptr、
terminate_handler、read_symlink）；一个抓准「存在理由」的短例子（10-20 行）能把学习难度降到最低，
让读者记住并在代码里真用起来。今天 8 个话题的路径都是：**读原文（标准/设计文档/man page）→ 实测
（多编译器/最小用例）→ 写成短例子并在页面留下可核对的条文与实测依据**。

## 六、犯过的错（如实记录）
1. **HTML 双转义**（12-23，10 页）：提交脚本缺 html.unescape，页面 `&amp;` 变 `&amp;amp;`；Cubbi 192664–192670
   回滚，我修脚本并扫全部 47 页归零 + 在 User talk:Cubbi 道歉说明。
2. **bad_expected_access 的 `||` 截断**（192216 起）：裸 `||` 被 {{example}} 模板当管道符，示例渲染截断；
   12-24 用 `{{!}}` 修（192675）。
3. **stof 注释里的 `|`**：同样破模板，192631 去掉。
4. **symlink_tool 第一版边分类边删**：把链上游删掉后剩下的链被误判 dangling（255 树: ok4/dangling248/cyclic3）；
   改为先全部分类再统一删除（ok147/dangling1/cyclic107）。
5. （方法坑）在 /home/nick 下建临时目录后 rm 被 bash 护栏拒（不在声明根内）→ 实验一律放 /home/nick/workspace/_tmp 或 /tmp；
   `/tmp` 可执行文件需要 chmod 或用工作目录；`stat -L` 与 `readlink -f` 对长链结果不同（后者是 GNU 用户态实现）。

## 七、Not Done / 阻塞
- **PM（sager 55d2a500）**：sager 机 12-23 起断电（ping No route to host），PM notify 投不出去；本报告经 searchbot 代转。
- 网页端提交截图 0 张（Cloudflare 拦无头浏览器），历批同。
- full symlink_tool（100 行）未进 cppreference 页面（按操作员意见只留 29 行版例子），仅存报告与 study/evidence。
