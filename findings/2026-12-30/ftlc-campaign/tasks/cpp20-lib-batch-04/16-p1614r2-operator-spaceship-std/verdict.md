# 16-p1614r2-operator-spaceship-std — Adding <=> to the standard library

**判定：支持**

- **规范**：P1614R2；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/compare/three_way_comparable.html ; string/string/operator_cmp.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：为标准库类型补齐三路比较 <=>，与 defaulted operator<=> 组合。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**string/vector/pair/tuple/unique_ptr 的 <=> 与 <；defaulted operator<=> 的结构体 Pt（< <= ==）；strong_ordering 类型断言；三方 md5 e4b2afc037e0。n16neg（<=> 结果为 strong_ordering，不能隐式转 bool）run rc=1 三方一致。**
- **FTM**：__cpp_lib_three_way_comparison=201907L (all 3)
- **依据/备注**：case.cpp: three-way cc=0 run=0 same stdout md5 e4b2afc037e0c214d868299f79a1fc43 (int=1\nstr=1 1\nvec=1\npair=1 1\npt=1 1 0\ncat=1\nptr=1 1\n)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh
