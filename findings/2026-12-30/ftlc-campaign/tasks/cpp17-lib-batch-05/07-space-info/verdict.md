# 07-space-info

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::space_info`
- paper/DR: P0218R1
- 为什么引入: fs::space() 的返回值：capacity/free/available 三个 uintmax_t 字段（聚合）。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/space_info.html
- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/space.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.class.space.info.html

## 实测用例（case.cpp）

聚合初始化、fs::space(".") 字段关系 free<=capacity/available<=free、拷贝、缺失路径置 ec + 抛 filesystem_error 版本。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='field=100 20 10\nec=0 cap_pos=1 free_le_cap=1 avail_le_free=1\ncopy=1\nbad ec=1 cap=18446744073709551615 avail=18446744073709551615\nthrew=1\n' md5=acb148a53989
clang cc=0 run=0 stdout='field=100 20 10\nec=0 cap_pos=1 free_le_cap=1 avail_le_free=1\ncopy=1\nbad ec=1 cap=18446744073709551615 avail=18446744073709551615\nthrew=1\n' md5=acb148a53989
ftlc  cc=0 run=0 stdout='field=100 20 10\nec=0 cap_pos=1 free_le_cap=1 avail_le_free=1\ncopy=1\nbad ec=1 cap=18446744073709551615 avail=18446744073709551615\nthrew=1\n' md5=acb148a53989
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 acb148a53989。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
