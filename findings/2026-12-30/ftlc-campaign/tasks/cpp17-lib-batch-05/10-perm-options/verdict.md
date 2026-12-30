# 10-perm-options

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::perm_options`
- paper/DR: P0218R1
- 为什么引入: permissions() 的行为位掩码：replace/add/remove 三个互斥组 + nofollow（不跟随符号链接）。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/perm_options.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.enum.perm.opts.html

## 实测用例（case.cpp）

replace/add/remove 对 mode 的变化、默认跟随符号链接、replace|nofollow 不改目标、位掩码运算。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='replace mode=3 ec=0\nadd mode=7 ec=0\nremove mode=5 ec=0\nopt_union=1\nfollowed=1 ec=0\nnofollow_target_unchanged=1 ec=95\npo=1\n' md5=883d7a4fc4ae
clang cc=0 run=0 stdout='replace mode=3 ec=0\nadd mode=7 ec=0\nremove mode=5 ec=0\nopt_union=1\nfollowed=1 ec=0\nnofollow_target_unchanged=1 ec=95\npo=1\n' md5=883d7a4fc4ae
ftlc  cc=0 run=0 stdout='replace mode=3 ec=0\nadd mode=7 ec=0\nremove mode=5 ec=0\nopt_union=1\nfollowed=1 ec=0\nnofollow_target_unchanged=1 ec=95\npo=1\n' md5=883d7a4fc4ae
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 883d7a4fc4ae。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
