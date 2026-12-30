# 01-path

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::path`
- paper/DR: P0218R1 (filesystem TS 入标准)
- 为什么引入: C++17 引入 <filesystem> 的头号类型 path，作为跨平台的路径抽象（分解/拼接/词法规范化/比较），LWG3657 补上 hash<path>。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/path.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.class.path.html

## 实测用例（case.cpp）

构造/分解（parent_path/filename/stem/extension/relative_path/root_*）、修改（replace_filename/replace_extension/remove_filename）、lexically_normal/lexically_relative/lexically_proximate、组件迭代、比较、generic_string/native 往返、空 path 边界。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='raw=/a/b/../c/./d.tar.gz\nnorm=/a/c/d.tar.gz\nparent=/a/b/../c/. fn=d.tar.gz stem=d.tar ext=.gz\nhas_ext=1 has_root=1 has_rel=1 is_abs=1\nroot=/ rootname= relpath=dir\nq=base/x.txt/sub.bak\nrepl=dir/file.md\nreplfn=dir/other\nnoext=a.b\ncomps=,a,b,c,\ncmp=1 1 1\nslashabs=/abs\nslash=a/b/\nlexrel=b/c\nlexrel_same=.\nlexrel_none=../../x/y\nlexprox=../../x/y\ngeneric=a\\b/c native_is_same=1\nempty=1 emptysize=0 emptyfn' md5=084f718b0b34
clang cc=0 run=0 stdout='raw=/a/b/../c/./d.tar.gz\nnorm=/a/c/d.tar.gz\nparent=/a/b/../c/. fn=d.tar.gz stem=d.tar ext=.gz\nhas_ext=1 has_root=1 has_rel=1 is_abs=1\nroot=/ rootname= relpath=dir\nq=base/x.txt/sub.bak\nrepl=dir/file.md\nreplfn=dir/other\nnoext=a.b\ncomps=,a,b,c,\ncmp=1 1 1\nslashabs=/abs\nslash=a/b/\nlexrel=b/c\nlexrel_same=.\nlexrel_none=../../x/y\nlexprox=../../x/y\ngeneric=a\\b/c native_is_same=1\nempty=1 emptysize=0 emptyfn' md5=084f718b0b34
ftlc  cc=0 run=0 stdout='raw=/a/b/../c/./d.tar.gz\nnorm=/a/c/d.tar.gz\nparent=/a/b/../c/. fn=d.tar.gz stem=d.tar ext=.gz\nhas_ext=1 has_root=1 has_rel=1 is_abs=1\nroot=/ rootname= relpath=dir\nq=base/x.txt/sub.bak\nrepl=dir/file.md\nreplfn=dir/other\nnoext=a.b\ncomps=,a,b,c,\ncmp=1 1 1\nslashabs=/abs\nslash=a/b/\nlexrel=b/c\nlexrel_same=.\nlexrel_none=../../x/y\nlexprox=../../x/y\ngeneric=a\\b/c native_is_same=1\nempty=1 emptysize=0 emptyfn' md5=084f718b0b34
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 084f718b0b34（raw/norm/parent/fn/stem/ext、has_*、root、query、replace、components、cmp、lexrel/lexprox、generic、empty 全一致）；__cpp_lib_filesystem=201703L 三方一致。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
