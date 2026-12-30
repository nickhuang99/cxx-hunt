# optional-transform — 判定: DIFF

**特性**：optional::transform (P0798R8) | **page**：`utility/optional/transform`
**为什么引入**：monadic map on optional: wraps f's result in optional<U> (U must be a non-array object type)
**引用**：cppreference 本地镜像 `en/cpp/utility/optional/transform.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P0798R8)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 2dce795a9026fd88f404a8b9905a5a1f | `a=6 b_has=0 c=v3 d=104 o_moved=1 chain=18~` |
| clang 23.1.7 | 0 | 0 | 2dce795a9026fd88f404a8b9905a5a1f | `a=6 b_has=0 c=v3 d=104 o_moved=1 chain=18~` |
| ftlc 0.5.5 | 0 | 0 | 2dce795a9026fd88f404a8b9905a5a1f | `a=6 b_has=0 c=v3 d=104 o_moved=1 chain=18~` |


## 判定依据（DIFF — known #1048 part 3）
- **case.cpp（正向）**：三方 cc=0 rc=0 同 md5（2dce795a9026fd88f404a8b9905a5a1f）——4 个重载、U = remove_cv_t<invoke_result_t>、optional<long>/optional<string>、链式。
- **neg.cpp（负例，[optional.monadic]/7-8,10-11：U 必须是非数组对象类型）**：`transform([](int& x)->int& { return x; })` — gcc/clang cc=1（`union member may not have reference type`）；ftlc cc=0 打印 `42`。
- 即 **known #1048 第 3 条**，**no new issue**。
