# std::aligned_alloc (C++17, <cstdlib>) — 三方实测（C++17）

## 判定
**支持**

## 为什么引入（[why]）
C11 的 `aligned_alloc` 经 P0063R3 并入 C++17，提供按任意 2 的幂对齐分配（之前的 `posix_memalign`/`_mm_malloc` 非标准）。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/c/aligned_alloc.html`

## 用例
- `case.cpp`（md5 `ed5539ef79f4` 三方一致）：64/128 分配非空且 64 对齐、memset 写末字节 `byte=ab`、`8/16/32/256` 四种对齐各自成功、`size=0` 三方均返回非空（`zero_null=0`）。
- FTM：`__cpp_lib_aligned_alloc` 三家都未定义（不是 lib 宏，gcc/clang 亦无）。

## 环境与复现
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- stdout 全文见 `result.txt`，逐命令见 `cmd.txt`；复现：`python3 ../run_batch.py <feature-id>`

