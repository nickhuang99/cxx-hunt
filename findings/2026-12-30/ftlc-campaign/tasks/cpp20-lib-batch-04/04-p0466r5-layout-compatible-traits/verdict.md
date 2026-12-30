# 04-p0466r5-layout-compatible-traits — Layout-compatibility and pointer-interconvertibility traits (FTM)* (FTM)*

**判定：支持**

- **规范**：P0466R5；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_layout_compatible.html ; types/is_pointer_interconvertible_base_of.html ; types/is_corresponding_member.html ; types/is_pointer_interconvertible_with_class.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：布局兼容与指针可互转（pointer-interconvertible）类型特征，支持底层/序列化泛型代码。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**正例 case.cpp：is_layout_compatible_v<A,B>=1 / <A,C>=0、is_pointer_interconvertible_base_of_v<Base,Derived>(空基类)=1 / <Base,NonStd>=0 / <DataBase,NotInter>=0 / <Base,Base>=1、基类偏移 0；三方 md5 275ddf8ad758。is_corresponding_member / is_pointer_interconvertible_with_class：gcc 与 ftlc code=0 输出 `1 1`、clang 23.1.7 报 no member（其 __has_builtin 两个 builtin 均假，libstdc++ 未提供）→ 是 clang/libstdc++ 侧组合差异，非 ftlc 缺陷（n04corr.cpp/n04corr2.cpp）。**
- **FTM**：__cpp_lib_is_layout_compatible=201907L, __cpp_lib_is_pointer_interconvertible=201907L (all 3)
- **依据/备注**：case.cpp: three-way cc=0 run=0 same stdout md5 275ddf8ad75832cb626c5340fabe9715 (1 0 1 0 0 1\nb_off=0\n)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh
