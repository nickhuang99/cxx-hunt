# 09-lwg2112-is_final — 支持

**feature**：std::is_final · **paper**：LWG2112
- **规范/为什么引入**：LWG2112 解决提出 `std::is_final`（LWG2112 fix 后进入 C++14）：final 类/union 为 true，其余为 false。cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_final.html` 明确：对 incomplete class 的行为是 undefined。
- **用例**：`case.cpp`：普通类/派生类/final 类/final union/普通 union/int/指针/引用，以及 FTM。
- **三方实测**：gcc/clang/ftlc 全 cc=0, run=0，md5 `bb3f28cad73ea63a1ac649baece9ada6`（含 `ftm=201402L` 三方同）一致 → **支持**。
- **探针**：`u2`/`s6`（`is_final<Incomplete>`）— gcc=clang cc=1（libstdc++ 要求完整类型），ftlc cc=0 输出 0。cppreference 写明 incomplete class 是 **undefined behavior**，不要求诊断 → 不算 DIFF，仅记录。`r4`（enum/final/enum class/void/const F/`int&&`/`F&`）三方 `000100` 一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`。
