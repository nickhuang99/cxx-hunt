# n2659-thread-local-storage — 支持

**Feature**: Thread-local storage — N2659 — ISO C++11 [basic.stc.thread]（`thread_local` 存储期）
**Why introduced**: 每个线程一份的 storage（`thread_local`），初值在首次 odr-use 前初始化、线程退出时销毁；无它线程内状态只能塞 `pthread_key`。
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/storage_duration.html`（"thread storage duration (since C++11)"）；cxx-2026-12-02 [basic.stc.thread]。

## 用例（穿透）
- `case.cpp`：`thread_local int`、`thread_local` 数组、`static thread_local` 类成员、函数内 `static thread_local`；子线程读到父线程写入前的初值（5/100）、子线程修改不回传（parent_tls=7 / member=100 / arr=20）、`counter=1 2`。三方 cc=0 run=0，stdout 逐字节相同 md5 `238b8ca1c963560fc797c61e059a77fe`。
- `tls_dtor.cpp`（非平凡 ctor/dtor 的 thread_local 动态初始化 + 主线程退出析构顺序）：三方 md5 `9c92a0a2f83bec3cc4be278a8039558b`（`ctor 1 main / main sees 1 main / dtor 1 main`）。
- `tls_addr.cpp`（线程间 `&x` 不同地址，`diff=1 main_x=0`）：三方 md5 `d1609e76bc33f598e798536f8f9db5b5`。
- `e_tls_static_init.cpp`（`static thread_local int b = a + 4;` 动态初始化）：三方 md5 `89f4b0a1ddf34ccdaf1d2e0ad739121a`（`3 7`）。

## 判定：支持
