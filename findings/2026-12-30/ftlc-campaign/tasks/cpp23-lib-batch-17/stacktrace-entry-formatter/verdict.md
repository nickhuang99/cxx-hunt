# stacktrace-entry-formatter — 判定: DIFF

**特性**：std::formatter<std::stacktrace_entry> (P0881R7+P2693R1) | **page**：`utility/stacktrace entry/formatter`
**为什么引入**：std::format support for std::stacktrace_entry (to_string with fill/align/width)
**引用**：cppreference 本地镜像 `en/cpp/utility/stacktrace_entry/formatter.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P0881R7+P2693R1)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 64389df3d9eac88a221573c040e4d551 | `eq_to_string=1 width_pad=1 wsize=60 nonempty=1~` |
| clang 23.1.7 | 0 | 0 | 64389df3d9eac88a221573c040e4d551 | `eq_to_string=1 width_pad=1 wsize=60 nonempty=1~` |
| ftlc 0.5.5 | 1 | NR | none | `` |

- ftlc_err: `/home/nick/workspace/01a2c644-674a-76a0-86fe-0a9bfba6062e/findings/2026-12-30/ftlc-campaign/tasks/cpp23-lib-batch-17/stacktrace-entry-formatter/case.cpp:9:19: error: incomplete type 'std::tuple_size<s`

## 判定依据（DIFF — known #1251）
- gcc/clang cc=0，`std::format("{}", e) == std::to_string(e)`，`{:>60}` 宽度填充到 60，非空；ftlc cc=1 `error: incomplete type 'std::tuple_size<std::stacktrace_entry>'`。
- 同 **known #1251**（P2693R1 formatter 缺失）根因，**no new issue**。
- 说明：`std::to_string(stacktrace_entry)` 在 gcc/clang 是自由函数（无参），ftlc 的 `<stacktrace>` 中也是 id 声明但 formatter 路径直接失败。
