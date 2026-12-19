# cppref-runtime-matrix — 7 个 cppreference 例子的「编译 + 真运行」全编译器矩阵

日期：2026-12-19。数据文件：`cppref-runtime-15compilers.tsv`（同目录）。

## 一、口径（先读）

- **编译器来源**：唯一来源 `tools/compilers.sh`（本仓库文件，逐条 `source` 后遍历 `GCC_LIST` + `CLANG_LIST`）。
  该文件当前登记 **13 个** 编译器：4 个 GCC + 9 个 clang。
  文件名里的「15compilers」是任务名义名；本机 `tools/compilers.sh` 实际条目是 13，
  另外 `tools/compilers.tsv` 的 15 行里有 3 行（gcc7/gcc9/gcc12）`cxx_frontend=absent`，
  所以本矩阵的行数按 13 × 7 = **91** 行计，一格不多一格不少。
- **例子**：7 个 cppreference 例源码取自 `study/2026-12-19/evidence/*_example.cpp`（同 7 个文件副本在 `findings/2026-12-19/`）。
- **编译标准**：常规 5 例 `-std=c++20`；C++23 两例（bad_expected_access / common_type_tuple）用 `-std=c++23`，
  clang 13.0.1/14.0.6/15.0.7/16.0.6 这四个版本不接受 `c++23` 拼写（空 TU `-fsyntax-only` 实测）
  所以对这 4 个 clang 用 `-std=c++2b`（其它编译器用 `-std=c++23`）。
- **编译命令**：`clang` 一律带 `tools/compilers.sh` 的 `CC_INC` 与 `CC_LIB`（系统 libstdc++-11 头库）；
  clang 23.1.7 这条路径 `.../bin/clang-23` 裸链接会缺 libstdc++ 符号（实测），本矩阵对它额外加 `-lstdc++`（note 列已标注）。
- **运行**：真跑二进制，取退出码。GCC 14.4.0 / 15.3.0 / 16.2.0 三条源码构建的运行库在各自 lib64 下，
  运行时注入 `LD_LIBRARY_PATH=<该版本 lib64>`（否则报 `GLIBCXX_3.4.32 not found`，note 列已标注）。
- **output_match**：运行 stdout 与该例预期输出比对。`match` 逐字符相同；`arrive_and_wait` 是线程交错，按无序行集合比对记
  `match(unordered)`；编译失败没有输出记 `not_run`。
- **未跑 = `not_run`**：编译失败（compile_rc≠0）的格子 run_rc / output_match 一律写 `not_run`，不写 0。

## 二、计数结论（与 TSV 逐格一致，可用 awk 复算）

| 项 | 数 |
|---|---|
| 例子数 | 7 |
| 编译器数 | 13 |
| 总格数 | **91**（7 × 13） |
| compile_rc=0 | **71** |
| run_rc=0 | **71** |
| output_match 命中 | **71**（58 个 `match` + 13 个 `match(unordered)`） |
| not_run（编译失败，未跑） | **20** |

### 按例

| example | 行数 | compile_rc=0 | run_rc=0 | output_match | 未跑 |
|---|---|---|---|---|---|
| is_swappable_example.cpp | 13 | 13 | 13 | 13 | 0 |
| stof_example.cpp | 13 | 13 | 13 | 13 | 0 |
| arrive_and_wait_example.cpp | 13 | 13 | 13 | 13（unordered） | 0 |
| request_stop_example.cpp | 13 | 13 | 13 | 13 | 0 |
| strong_order_example.cpp | 13 | 13 | 13 | 13 | 0 |
| bad_expected_access_example.cpp | 13 | 3 | 3 | 3 | 10 |
| common_type_tuple_example.cpp | 13 | 3 | 3 | 3 | 10 |

### 编译失败那 20 格的分类（不是编译器 bug，是库不支持）

| 例 | 失败的编译器 | 根因（实测报错） |
|---|---|---|
| bad_expected_access（C++23 `<expected>`） | gcc11.4.0、clang13/14/15/16/17.0.6、clang20/21/22/23.1.7（共 10 个） | 本机 libstdc++ 是 11 版，无 `<expected>` 头（gcc11 直报 `expected: No such file or directory`，clang13-17 报 `no member named 'expected'`，clang20+ 报 `redefinition of 'unexpected'` 头冲突）。gcc14/15/16 三条用各自的新 libstdc++，**3/3 编译运行通过** |
| common_type<tuple>（C++23 P2165） | 同上 10 个 | libstdc++-11 没有 tuple 的 `common_type` 特化：`no type named 'type' in 'std::common_type<std::tuple<int,double>, std::tuple<long,float>>'`。gcc14/15/16 **3/3 通过** |

**结论**：7 例里 5 例在 13/13 编译器上「编译 rc=0 + 运行 rc=0 + 输出匹配」；
另外 2 例（C++23 库特性）只在带新 libstdc++ 的 3 个 GCC（14.4.0 / 15.3.0 / 16.2.0）上跑通，
其余 10 个（gcc11 + 9 个 clang，全部链 libstdc++-11）因**库不支持**编译失败，记 not_run 而非 0。

## 三、复算命令

```bash
T=/home/nick/diabloforum/study/2026-12-19/evidence/cppref-runtime-15compilers.tsv
awk -F'\t' 'NR>1{n++; if($4==0)c0++; if($5==0)r0++; if($6!="not_run")m++; else nr++}
  END{print "rows="n" compile0="c0" run0="r0" matched="m" notrun="nr}' "$T"
# rows=91 compile0=71 run0=71 matched=71 notrun=20
```

## 四、诚实边界

- 矩阵运行主脚本与逐格编译/运行日志放在 `/tmp`（`/tmp/cppref-probe/`），不进 git（不在交付树里）；TSV 本身是实测结果原样落盘。
- 编译失败 = 未运行，run_rc 与 output_match 记为 `not_run`，没有伪造 0。
- 文件名沿任务名 `cppref-runtime-15compilers.tsv`，实际编译器官网登记是 13 个（见第一节）。
