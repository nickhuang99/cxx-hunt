# FTLC 0.5.5 C++ 标准支持矩阵（实测，2026-12-30）

机器 HP。ftlc 0.5.5 (x64-linux, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7)，源码树 /tmp/rysana-os-ftlc-04df8fc (=master 04df8fc)。
本地 cppreference 镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/。

## 0. 官方有没有支持矩阵？—— 没有
- 仓库 docs/ 11 个文件（agents/build/changes/command-line/diagnostics/differences/install/library/plugins/start-here/targets）无 conformance/status 表；readme.md 无。
- rysana.com/ftlc 网页 curl 拿不到（超时/空），无 status 页。
- GitHub 671 个 open issue 里也没有「support matrix」类 issue；但有 **#701**「`<version>`: 43 feature-test macros are not defined and 15 have an older value, although the features work」(2026-12-27, open, 0 comments) — 别人也发现了 feature-test 宏缺失。
→ 结论：**只能自己测**（本目录即开始）。

## 1. Feature-test 宏（ftm-matrix.tsv, 205 行 / ftm-missing.txt 41 个缺）
来源：cppreference feature_test.html 表（标准规定的 __cpp_ 宏，仅 C++17/20/23 共 204 个，去重）。
- ftlc -std=c++23 -dM -E 定义 **208 个 `__cpp_`** 宏（gcc 16.2 = 269，clang 23 = 221）。
- 204 个 C++17/20/23 标准宏里 **ftlc 定义 163 个，缺 41 个**（C++17 缺 11 / C++20 缺 10 / C++23 缺 20，清单 ftm-missing.txt）。
- 缺的典型：`__cpp_lib_mdspan` `__cpp_lib_flat_map` `__cpp_lib_flat_set` `__cpp_lib_generator` `__cpp_lib_stacktrace` `__cpp_lib_shared_mutex` `__cpp_lib_containers_ranges` `__cpp_lib_common_reference` `__cpp_named_character_escapes` `__cpp_modules`。
- **宏缺失≠功能缺失**：实测 `std::mdspan`(extents)、`std::flat_map`、`std::stacktrace::current()`、`std::generator`、`std::shared_mutex` 都能编译并能运行；但按标准 [version.syn] 宏本应存在 → 是 issue 级缺陷（与 #701 同族，我们的 41 条 = 新数据）。
- 真不支持：`__cpp_named_character_escapes`（`\N{LATIN SMALL LETTER A}` → `error: FTLC does not support named universal character escapes (\N{...})`）；通用 modules（`module foo;`/`import foo;` → `FTLC does not support modules`）。
- 特殊：`import std;` 被 parse_decls.cpp:5781 import_std() 当空语句跳过（`pos_ += n+1`），不是真 module。

## 2. 已实测行为（examples-run/、probe）
- 无 include 就能用 `std::string/std::vector/std::function/uint32_t/size_t`（gcc 拒绝）——库镜像哲学。
- `std::map` 等其余需头；`import std;` 后 std::map 可编译（import_std 空语句 + 库镜像）。
- `__FTL_STRICT_STD` 等 FTLC 内部宏在用户代码里不可见（q_macro 实测 rc=0=未定义）。

## 3. 待做（继续）
- 用 cppreference 例子 + ISO 条文示例逐条测 C++17/20/23/26 各项（语言 + 库），分四态：支持 / 不支持 / 宏缺但可用 / 宏有但错。
- 差分：gcc16.2 vs clang23 vs ftlc 同程序跑 stdout/exit code（语义错编译）。
