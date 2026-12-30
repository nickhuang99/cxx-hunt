# 08-last_write_time

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::last_write_time`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 以 file_time_type 读写最后修改时间（POSIX st_mtime / futimens），替代 utime

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/last_write_time.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

last_write_time(path) 可读、大于 file_time_type::min()；设 t0+1h 后读回 delta_sec=0（同粒度一致）；缺失路径 ec 重载返回 file_time_type::min() 且置 ec；无 ec 重载抛异常

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='readable=1 above_epoch=1\nset_ec=0\ndelta_sec=0\nsame_t=1\nmissing_is_min=1 ec_ok=1\nthrew=1\n' md5=06e6845d82f8
clang cc=0 run=0 stdout='readable=1 above_epoch=1\nset_ec=0\ndelta_sec=0\nsame_t=1\nmissing_is_min=1 ec_ok=1\nthrew=1\n' md5=06e6845d82f8
ftlc  cc=0 run=0 stdout='readable=1 above_epoch=1\nset_ec=0\ndelta_sec=0\nsame_t=1\nmissing_is_min=1 ec_ok=1\nthrew=1\n' md5=06e6845d82f8
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=06e6845d82f8（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。

## 补充探针（已跑，证据在 /home/nick/.gopi/sessions/01a2c5a4-c2c5-702f-bffc-790f7f32e78f/probes/p_lwt_epoch.cpp）

三方 cc=0 run=0 同 md5 17515690673b：设 now 读回 |delta|<=1s；设 20 年前时间可设回读。
