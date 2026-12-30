# 13-file-time-type

## 判定

**DIFF**

## feature / 为什么引入（why）

- feature: `std::filesystem::file_time_type`
- paper/DR: P0218R1
- 为什么引入: 文件的修改时间类型：duration<实现定义 rep, 周期> 的 TrivialClock（file_clock），last_write_time 的读/写参数。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/file_time_type.html
- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/last_write_time.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.class.file.time.type.html

## 实测用例（case.cpp）

clock::period、rep 整数、duration 等价、max>min、last_write_time 读/加 1000s 后写回读校验、time_since_epoch 往返、缺失路径 ec / 写缺失 set_bad。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='period=1/1000000000\nrep_is_int=1 dur=0\nminmax=1\nec=0\narith=1 cmp=1\nset=1 ec=0\nroundtrip=1\nbad_ec=1 same_zero=0\nset_bad=1\n' md5=98e77667d859
clang cc=0 run=0 stdout='period=1/1000000000\nrep_is_int=1 dur=0\nminmax=1\nec=0\narith=1 cmp=1\nset=1 ec=0\nroundtrip=1\nbad_ec=1 same_zero=0\nset_bad=1\n' md5=98e77667d859
ftlc  cc=0 run=0 stdout='period=1/1000000000\nrep_is_int=1 dur=0\nminmax=1\nec=0\narith=1 cmp=1\nset=1 ec=0\nroundtrip=1\nbad_ec=1 same_zero=0\nset_bad=1\n' md5=98e77667d859

## probe_is_clock.cpp
gcc   cc=1 run=n/a stdout='' md5=-
      stderr[0]: 13-file-time-type/probe_is_clock.cpp:4:28: error: 'is_clock' is not a member of 'std::chrono'
clang cc=1 run=n/a stdout='' md5=-
      stderr[0]: 13-file-time-type/probe_is_clock.cpp:4:28: error: no member named 'is_clock' in namespace 'std::chrono'
ftlc  cc=0 run=0 stdout='' md5=-
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 98e77667d859（period=1/1000000000 等 10 行全一致）。DIFF(probe_is_clock.cpp 最小复现): std::chrono::is_clock 是 C++20 库特性（[time.traits.is.clock]，<chrono>）；-std=c++17 下 gcc 16.2.0 / clang 23.1.7 均 cc=1（'is_clock' is not a member of 'std::chrono'），ftlc 0.5.5 cc=0 并 accept（static_assert is_clock<system_clock> 通过），且 -std=c++17/20/23 都收，源码 src/rt/prelude/chrono.hpp:295 无条件定义 is_clock → ftlc 接受 ill-formed 的 C++17 程序（C++20 特性泄漏入 C++17；同族 #1330/#1329/$1233 先例）。ftlc docs/differences.md:33-35 声明 -std<c++26 一律按 C++23 编译（HP 可能据此判 by-design）。GitHub 查重 is_clock/chrono is_clock 均 0 命中，见 dedup-search.txt + issue-draft.md。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
