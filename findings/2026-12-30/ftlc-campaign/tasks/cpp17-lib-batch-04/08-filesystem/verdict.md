# 08-filesystem

## 判定

**支持**

## 为什么引入（why）

P0218R1 + P0219R1 引入 std::filesystem：路径操作、目录遍历、文件状态与文件系统操作，动机是给 C++ 标准提供可移植文件系统能力（源自 Boost.Filesystem）。

## 文档（本地 cppreference 镜像）

cppreference: filesystem.html, filesystem/path.html, filesystem/directory_iterator.html, filesystem/copy_file.html（CP root: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）

## 实测

case.cpp: create_directory、exists、file_size=5、is_regular_file、path::lexically_normal("a/b/../c/./d.txt")=a/c/d.txt、filename/stem/extension、directory_iterator 数 1 项、rename、copy_file(overwrite_existing)、remove_all，ec 均为 0；三方输出完全一致 md5 3b2dc785c39e396d3c8766843441c739 rv=0。（在沙盒 TMPDIR 下读写，无共享污染。）FTM: __cpp_lib_filesystem=201703L 三方一致。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒。
