# 03-p0408r7-stringbuf-buffer — Efficient access to std::basic_stringbuf's buffer

**判定：DIFF**

- **规范**：P0408R7；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_stringbuf.html ; io/basic_stringbuf/basic_stringbuf.html（overload (14) since C++20）`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：免拷贝访问 stringbuf 缓冲区（view()），并按 P0408R7 增加 (stringbuf&&, const Allocator&) 构造等。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**正例 case.cpp：view() 返回 string_view、str()&& 移动、std::string 实参构造（StringViewLike 构造为 C++26 P2495R3 不计）、空缓冲区 view()==0、写入后 view 反映内容；三方 cc=0 同输出 md5 18c9c27f50e5；n03view.cpp（写后 view）三方同 md5 1500a4a5。**反例 repro_min.cpp / n03alloc.cpp**：`std::stringbuf b(std::move(a), std::allocator<char>());` gcc/clang cc=0 run=0，ftlc cc=1 → DIFF。ftlc 内嵌镜像 src/rt/prelude/iostream.hpp:1548 的 `basic_stringbuf<char,...>` 全特化只有 move ctor + swap，无 (stringbuf&&, const Allocator&)；通用模板 :1447 有该重载但被特化覆盖。最小复现 repro_min.cpp，查重 dedup-search.txt，issue-draft.md。**
- **FTM**：__cpp_lib_sstream_from_string_view 为 C++26 P2495R3，不属于 P0408R7；本批不以其缺失判负（实测 ftlc/gcc 均未默认定义）
- **依据/备注**：正例 / 反例 n03alloc：C++20 新增 basic_stringbuf(basic_stringbuf&&, const Allocator&)（P0408R7, [stringbuf.cons] overload (14)）：gcc_cc=0 clang_cc=0 ftlc_cc=1（error: no matching constructor for call to 'std::stringbuf(std::stringbuf, std::allocator<char>)'）；ftlc 内嵌镜像 src/rt/prelude/iostream.hpp:1548 的 basic_stringbuf<char> 特化只有 move 构造，缺 (rvalue, allocator) 重载（通用模板 1447 有一个）。min: repro_min.cpp → issue-draft.md
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh
