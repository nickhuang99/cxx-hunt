# 03-directory-entry

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::directory_entry`
- paper/DR: P0218R1（LWG 3171 operator<< 修复）
- 为什么引入: directory_iterator 的 value_type：缓存一次目录项的状态，提供 is_directory/is_regular_file/file_size/last_write_time/refresh 等观察者。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/directory_entry.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.class.directory.entry.html

## 实测用例（case.cpp）

构造/缓存 status/symlink_status、is_directory/is_regular_file/is_symlink、file_size、exists、refresh、operator const path&、缺失路径边界。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='file.txt:1,1,0,0,1,0\nlink:1,1,0,1,1,1\nsub:1,0,1,0,0,0\nde ctor ec=0 size=6\nde path=rt/file.txt\nde op_path=1\nde refresh=1\nmissing exists=0\nstatus_known=1\n' md5=734affb37d59
clang cc=0 run=0 stdout='file.txt:1,1,0,0,1,0\nlink:1,1,0,1,1,1\nsub:1,0,1,0,0,0\nde ctor ec=0 size=6\nde path=rt/file.txt\nde op_path=1\nde refresh=1\nmissing exists=0\nstatus_known=1\n' md5=734affb37d59
ftlc  cc=0 run=0 stdout='file.txt:1,1,0,0,1,0\nlink:1,1,0,1,1,1\nsub:1,0,1,0,0,0\nde ctor ec=0 size=6\nde path=rt/file.txt\nde op_path=1\nde refresh=1\nmissing exists=0\nstatus_known=1\n' md5=734affb37d59
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 734affb37d59。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
