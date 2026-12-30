# 10-unique_ptr_operator_ltlt — operator<<(std::unique_ptr)

- **判定**：**支持**
- **页面/规范**：cppreference 本地 `memory/unique_ptr/operator_ltlt.html`（`operator<<(basic_ostream&, const unique_ptr<Y,D>&)` since C++20）；规范：ISO C++20 [util.smartptr.unique.ostream]；提案 P0758R1 / [util.smartptr.unique.ostream]
- **为什么引入**：给 `unique_ptr` 加流插入（此前只有 `shared_ptr` 有）——把 `get()` 按 `const void*` 打印，便于调试/null 检查；空指针打印形式（`0x0`）由实现定义，故只用形状判断。
- **用例**（`case.cpp`）：`unique_ptr<int>` 非空与空分别插入 `ostringstream`，断言非空输出以 `0x` 起、含 `0x`、总长 ≥3。
- **实测**：case.cpp 三方 cc=0 run=0 md5 6aed1b6b3e753d874ac9f4ba3b087c8c 一致（`nonnull_len=1 null_len=0 same_as_ptr=1|null_is=1|size_ge=1|`）。
- **备注**：输出具体地址因 ASLR 每次不同，故只断言**形状**；三方 md5 一致（`nonnull_len=1 null_len=0 same_as_ptr=1|null_is=1|size_ge=1|`）。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
