# n2660-magic-statics — 支持

**Feature**: Dynamic initialization and destruction with concurrency (magic statics) — N2660 — ISO C++11 [stmt.dcl]/4（函数局部 static 初始化线程安全且只一次）
**Why introduced**: C++98 的函数局部 static 并发初始化有竞争（UB）；C++11 规定初始化单线程执行（阻塞其它线程）且只发生一次；析构按逆序、与线程安全登记。
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/initialization.html`；cppreference `storage_duration.html` / `initialization.html`；cxx-2026-12-02 [stmt.dcl]。

## 用例（穿透）
- `case.cpp`：4 线程并发 `get()`（局部 `static Obj o`），验证 `same=1 calls=1 v=42`（只构造一次）与 `counter()` 的 `c=4`。三方 cc=0 run=0，stdout 逐字节相同 md5 `c163d5a9b1be3fd7d6b571235c2b9972`。
- `magic_exc.cpp`：初始化抛异常时（[stmt.dcl]/4：初始化未完成不视为已初始化）下次重试成功（`attempts=2, b=77`）、类成员 static 局部、模板 static。三方 md5 `01be3473d7c62cc43f08b0006b27f10c`。
- `e_magic_nested.cpp`：成员函数内局部 static 递增（三次/两次调用固定顺序）`6 7`：三方 md5 `d72187e08a0e7e498e318c26a635827e`。注：首版写 `printf("%d %d", A::f(), A::f())` 时 gcc/ftlc 得 `7 6`、clang 得 `6 7` —— 求值序未指定（不是 magic statics 差异），改为分段调用后三方一致。
- FTM：`__cpp_threadsafe_static_init` ftlc=gcc=clang=200806L。

## 判定：支持
