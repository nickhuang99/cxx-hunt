# 02-p0325r4-to-array — std::to_array() (FTM)*

**判定：支持**

- **规范**：P0325R4；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/array/to_array.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：从 C 数组/字符串字面量直接构造 std::array，自动推导长度。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**is_same 检查：to_array(a) -> array<int,3>、to_array({1,2,3}) -> array<int,3>、to_array("abc") -> array<char,4>（含 '\0'）、u"hi" -> array<char16_t,3>；rvalue 数组 move 构造（打印 mv 标记）、constexpr to_array 可用；三方 md5 f4a7352d1cee。反例 n02empty.cpp `to_array({})` 空初始化列表三方同拒 cc=1。**
- **FTM**：__cpp_lib_to_array=201907L (all 3)
- **依据/备注**：case.cpp: three-way cc=0 run=0 same stdout md5 f4a7352d1ceedf6040c71856103f983a (mv1 3 4 4 7\n6 0\n)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh
