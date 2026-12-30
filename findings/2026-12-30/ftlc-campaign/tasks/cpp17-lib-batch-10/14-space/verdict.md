# 14-space

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::space`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 按 POSIX statvfs 返回 space_info（容量/空闲/可用字节数）

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/space.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

space(".") 返回正 capacity/free/available；available<=free 且 free<=capacity；"/" 可读；缺失路径 ec 置位且三成员均为 uintmax_t(-1)；抛重载生效

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='ec=0 cap_pos=1 free_pos=1 avail_pos=1\nle=1 cap_ge_free=1 free_ge_avail=1\nroot_cap_pos=1 root_ec=0\nmissing_ec=1 all_neg=1\nthrew=1\n' md5=777e7e326294
clang cc=0 run=0 stdout='ec=0 cap_pos=1 free_pos=1 avail_pos=1\nle=1 cap_ge_free=1 free_ge_avail=1\nroot_cap_pos=1 root_ec=0\nmissing_ec=1 all_neg=1\nthrew=1\n' md5=777e7e326294
ftlc  cc=0 run=0 stdout='ec=0 cap_pos=1 free_pos=1 avail_pos=1\nle=1 cap_ge_free=1 free_ge_avail=1\nroot_cap_pos=1 root_ec=0\nmissing_ec=1 all_neg=1\nthrew=1\n' md5=777e7e326294
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=777e7e326294（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。

## 补充探针（证据 probes/p_space_on_file.cpp）

三方 cc=0 run=0 同 md5 eebbb974022b：space(常规文件路径) 可读且与 space(".") capacity 相同。
