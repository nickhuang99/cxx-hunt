# 18-out-ptr-t-ptr - std::out_ptr_t::out_ptr (construct)

**判定：支持**

- **feature**：std::out_ptr_t::out_ptr (construct)（P1132R8）
- **page**：cppreference `en/cpp/memory/out_ptr_t/out_ptr.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/out_ptr_t/out_ptr.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | c68b24bd2501 | `ok 1\n` |
| clang | 0 | 0 | c68b24bd2501 | `ok 1\n` |
| ftlc | 0 | 0 | c68b24bd2501 | `ok 1\n` |
- **三方同输出**：true
- **备注**：positive form 三方 支持；附加观察（accepts-ill-formed, NEW candidate）：ftlc 接受 `std::out_ptr_t<int*&, int*>(raw)`（int* 无 release()）gcc/clang 报 static assertion → 见 repro_min.cpp 与 issue-draft.md
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。

- **附加观察（NEW candidate）**：ftlc 还接受了 `std::out_ptr_t<int*&, int*>(raw)`（pos 用例注释里的形态；gcc/clang cc=1 static_assert）→ repro_min_accept.cpp / dedup-search.txt / issue-draft.md
