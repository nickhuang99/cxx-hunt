# 16-clamp — 支持

## 判定
**支持**

## feature / 为什么引入（why）
- feature: `std::clamp`
- paper: P0025R1，ISO [alg.clamp]
- why: P0025R1 增加 constexpr clamp(v,lo,hi,comp) 返回实参引用，避免手写 min(max()) 的参数颠倒与重复求值。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/clamp.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 用例（case.cpp）
低/中/高夹取、greater 定制比较器、constexpr、返回引用与实参同址、decltype 为 const T&。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
case.cpp 三方 cc=0 run=0 md5 27ba4ee2f5d0 一致（低/中/高夹取、greater 定制、constexpr、返回引用地址相同、decltype const T&）

## 判定依据
case.cpp 三方 cc=0 run=0 md5 27ba4ee2f5d0 一致 → 支持。FTM 相关：__cpp_lib_parallel_algorithm=201603L、
__cpp_lib_execution=201902L（三方相同）；sample: __cpp_lib_sample=201603L（三方相同）。
