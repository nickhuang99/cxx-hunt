# 02-filesystem-error

## 判定

**DIFF**

## feature / 为什么引入（why）

- feature: `std::filesystem::filesystem_error`
- paper/DR: P0218R1 / LWG 3043（后置条件改写）
- 为什么引入: filesystem 库的抛异常重载统一抛 filesystem_error：携带 error_code + 零/一/两个相关 path，派生自 std::system_error。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/filesystem_error.html
- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/filesystem_error/filesystem_error.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.class.filesystem.error.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.filesystem.error.members.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/support.html

## 实测用例（case.cpp）

三个构造函数 (what,ec)/(what,p1,ec)/(what,p1,p2,ec) 的 code()/path1()/path2()/what() 后置条件、拷贝构造 what 相等、继承 system_error/exception、抛异常重载 file_size/copy_file 携带 path1/path2、error_code 重载不抛。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='c1 code=1 p1empty=1 p2empty=1 what=1\nc2 p1=only p2empty=1 code=1\nc3 p1=p1 p2=p2 code=1\nc4 equal_what=1 p1=p1\nsyserr=1\ncaught=1\nfile_size_throws=1 code_nonzero=1 p1=no_such_file_xyz_12345 p2empty=1\ncopy_throws=1 code_nonzero=1 p1=no_such_a_xyz_12345 p2=no_such_b_xyz_12345\nec_overload=1 sz=18446744073709551615\nfe5=1\n' md5=839da37e35bc
clang cc=0 run=0 stdout='c1 code=1 p1empty=1 p2empty=1 what=1\nc2 p1=only p2empty=1 code=1\nc3 p1=p1 p2=p2 code=1\nc4 equal_what=1 p1=p1\nsyserr=1\ncaught=1\nfile_size_throws=1 code_nonzero=1 p1=no_such_file_xyz_12345 p2empty=1\ncopy_throws=1 code_nonzero=1 p1=no_such_a_xyz_12345 p2=no_such_b_xyz_12345\nec_overload=1 sz=18446744073709551615\nfe5=1\n' md5=839da37e35bc
ftlc  cc=0 run=0 stdout='c1 code=1 p1empty=1 p2empty=1 what=1\nc2 p1=only p2empty=1 code=1\nc3 p1=p1 p2=p2 code=1\nc4 equal_what=1 p1=p1\nsyserr=1\ncaught=1\nfile_size_throws=1 code_nonzero=1 p1=no_such_file_xyz_12345 p2empty=1\ncopy_throws=1 code_nonzero=1 p1=no_such_a_xyz_12345 p2=no_such_b_xyz_12345\nec_overload=1 sz=18446744073709551615\nfe5=1\n' md5=839da37e35bc

## probe_noexcept.cpp
gcc   cc=0 run=0 stdout='nothrow_copy=1\n' md5=281c66c12b43
clang cc=0 run=0 stdout='nothrow_copy=1\n' md5=281c66c12b43
ftlc  cc=1 run=n/a stdout='' md5=-
      stderr[0]: 02-filesystem-error/probe_noexcept.cpp:7:15: error: static assertion failed: filesystem_error copy ctor must be noexcept per [fs.class.filesystem.error]
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 839da37e35bc（构造函数/后置条件/抛异常重载全部一致）。DIFF(probe_noexcept.cpp 最小复现): 标准 [support] 17.9.3/2（每个派生自 std::exception 的标准库类：拷贝构造与拷贝赋值均带非抛异常规格）+ cppreference filesystem_error/filesystem_error.html 声明 (4) filesystem_error(const filesystem_error&) noexcept；gcc 16.2.0 与 clang 23.1.7 均 cc=0 且 is_nothrow_copy_constructible<filesystem_error>==1（运行时输出 nothrow_copy=1，md5 281c66c12b43）；ftlc 0.5.5 cc=1，static assertion failed（is_nothrow_copy_constructible==0）→ ftlc 拒绝合法 C++17 程序（rejects-valid），源码 src/rt/prelude/filesystem.hpp:351 filesystem_error 类未声明拷贝构造/noexcept（隐式拷贝构造因基类 system_error、成员 path 的拷贝不 noexcept）。GitHub 查重 0 命中，见 dedup-search.txt + issue-draft.md。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
