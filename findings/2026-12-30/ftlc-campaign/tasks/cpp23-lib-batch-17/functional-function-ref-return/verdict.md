# functional-function-ref-return — 判定: 支持

**特性**：std::function reference-returning target (P2255R2) | **page**：`utility/functional/function`
**为什么引入**：C++23 makes function<const int&()> from a prvalue-returning callable ill-formed (dangling reference)
**引用**：cppreference 本地镜像 `en/cpp/utility/functional/function.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P2255R2)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 1a5dda1b87fd9972e0aed39e47fc6dc2 | `g=11 x=8 b=52 rh=8~prvalue_rejected=1~` |
| clang 23.1.7 | 0 | 0 | 1a5dda1b87fd9972e0aed39e47fc6dc2 | `g=11 x=8 b=52 rh=8~prvalue_rejected=1~` |
| ftlc 0.5.5 | 0 | 0 | 1a5dda1b87fd9972e0aed39e47fc6dc2 | `g=11 x=8 b=52 rh=8~prvalue_rejected=1~` |


## 判定依据（支持）
- 三方 cc=0 rc=0 同输出（md5 1a5dda1b87fd9972e0aed39e47fc6dc2）。
- 正向：`function<int&()>` 从返回 int& 的函数/函数对象/成员函数指针构造，调用赋值生效；`function<const int&()>` 从返回自身成员引用的 lambda 构造 OK。
- 负例（P2255R2 C++23）：`is_constructible_v<std::function<const int&()>, decltype(prvalue_lambda)> == false` 三方一致。
- 注：本行 feature 是 cppreference `function` 页 since-cxx23 的约束条目（reference 返回 + 临时绑定变为 ill-formed）。
