# 02-create_symlink

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::create_symlink / create_directory_symlink`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 把 POSIX symlink() 标准化，并用 create_directory_symlink 提示解析器这是目录链接

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/create_symlink.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

create_symlink 建文件符号链接（symlink_status=symlink，status 跟到 regular，size 通过链接=2）；create_directory_symlink 建目录链接（status=directory）；悬空链接创建成功且 status=not_found / symlink_status=symlink；目标已存在置 ec；父目录缺失抛异常

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='sym ec=0 is_symlink=1 is_reg=1\nread=t.txt target=t.txt size=2\ndirsym ec=0 target=d is_dir=1\ndangling ec=0 status_exists=0 is_symlink=1\ndup ec=1\nbadparent_threw=1\n' md5=5c477ef1b2e6
clang cc=0 run=0 stdout='sym ec=0 is_symlink=1 is_reg=1\nread=t.txt target=t.txt size=2\ndirsym ec=0 target=d is_dir=1\ndangling ec=0 status_exists=0 is_symlink=1\ndup ec=1\nbadparent_threw=1\n' md5=5c477ef1b2e6
ftlc  cc=0 run=0 stdout='sym ec=0 is_symlink=1 is_reg=1\nread=t.txt target=t.txt size=2\ndirsym ec=0 target=d is_dir=1\ndangling ec=0 status_exists=0 is_symlink=1\ndup ec=1\nbadparent_threw=1\n' md5=5c477ef1b2e6
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=5c477ef1b2e6（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。
