# P0063R3 — Major portion of C11 standard library

## 判定
**支持**

## 为什么引入（[why]）
P0063R3 让 C++17 的 `<cstdlib>`/`<ctime>`/`<cuchar>` 等纳入 C11 库的大部分新增（`aligned_alloc`、`timespec_get`、`quick_exit`/`at_quick_exit`、`mbrtoc16`/`c16rtomb` 等），使 C++ 与 C11 的基础 C 运行库接口对齐。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/cstdlib.html`、`ctime.html`、`cuchar.html`。

## 用例（case.cpp）
- `std::aligned_alloc(64, 128)`：非空且地址 %64==0，写入 0x5a 后回读，`free`；
- `std::timespec_get(&ts, TIME_UTC)` 返回 `TIME_UTC` 且 `tv_sec > 0`；
- `<cuchar>` 可重启 UTF-8 转换：`mbrtoc16` 把 "Aé" 的首字节转成 `u'A'`（返回 1）；`c16rtomb` 把 `u'A'` 编回 1 字节 `'A'`；
- `strlen` 基本调用。

补充探针 `probe.cpp`（三方一致）：`std::quick_exit(3)` → 进程 rc=3 且输出 `before`（`at_quick_exit` 回调不执行）。
另一次性的 4 字节 UTF-8（U+1F600）`mbrtoc16` 探针：三方都对输入返回 `(size_t)-1`（失败），但后续 `mbrtoc16` 返回 ftlc=clang=0、gcc=-1 —— 这是三方 C 库/头实现差异（gcc 侧路径不同），非 ftlc 缺陷，不入 case。

## 实测（-std=c++17 -O0）
| 编译器 | cc/run | stdout md5 |
|---|---|---|
| gcc 16.2.0 | 0/0 | bdba6885046f |
| clang 23.1.7 | 0/0 | bdba6885046f |
| ftlc 0.5.5 | 0/0 | bdba6885046f |

stdout：`1 1\n1\n1 1\n1 1\n1 1\n3\n` 三方一致。
备注：`__cpp_lib_aligned_alloc` / `__cpp_lib_timespec_get` / `__cpp_lib_mbrtoc16` 三方都未定义（这些不是标准 FTM）；`__cpp_lib_incomplete_container_elements` ftlc 缺失（gcc/clang=201505L）→ known #701 类。
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- 复现：`python3 ../run_batch.py <feature-id>`（逐命令见 cmd.txt）
