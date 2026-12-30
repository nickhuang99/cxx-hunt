# 12-directory-options

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::directory_options`
- paper/DR: P0218R1
- 为什么引入: directory_iterator 构造选项位掩码：none / follow_directory_symlink / skip_permission_denied。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/directory_options.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.enum.dir.opts.html

## 实测用例（case.cpp）

目录含指向目录的符号链接：默认不跟随、follow_directory_symlink 遍历条目更多、位掩码 &、带 options 的构造。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='dot=linkdir,out,real,\nfollow_bigger=1\nbm=1 1\nctor_opt=1\n' md5=8889eaecbf54
clang cc=0 run=0 stdout='dot=linkdir,out,real,\nfollow_bigger=1\nbm=1 1\nctor_opt=1\n' md5=8889eaecbf54
ftlc  cc=0 run=0 stdout='dot=linkdir,out,real,\nfollow_bigger=1\nbm=1 1\nctor_opt=1\n' md5=8889eaecbf54
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 8889eaecbf54。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
