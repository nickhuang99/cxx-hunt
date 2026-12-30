# 11-vector-bool-reference - std::vector<bool>::reference

**判定：支持**

- **feature**：std::vector<bool>::reference（N/A）
- **page**：cppreference `en/cpp/container/vector_bool/reference.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/vector_bool/reference.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 7a54fb81e741 | `3 0 0 0 1\n` |
| clang | 0 | 0 | 7a54fb81e741 | `3 0 0 0 1\n` |
| ftlc | 0 | 0 | 7a54fb81e741 | `3 0 0 0 1\n` |
- **三方同输出**：true
- **备注**：正例（flip/赋值/隐式转 bool）三方一致；附加观察：ftlc 的 std::vector<bool>::reference 实为 bool&（probe: std::is_same_v<R,bool&> ftlc=1 gcc/clang=0），= known #274，不另提
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
