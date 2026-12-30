# 13-hash-filesystem-path

## 判定

**支持**

## 为什么引入（why）

LWG3657（DR17 对 C++17）给 std::hash<std::filesystem::path> 提供定义，动机是让 path 能作为 unordered_map/unordered_set 的键（此前标准声明了 hash<path> 却无定义）。

## 文档（本地 cppreference 镜像）

cppreference: filesystem/path/hash.html, filesystem/path.html（CP root: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）

## 实测

case.cpp: std::hash<fs::path> 对相同 lexical path 哈希相等(h(a)==h(b)=1)、空 path 可哈希、unordered_set<path> 插入 a(=/tmp/x/../y)、b(=a)、c(/tmp/x/y) 得 set=2（a==b 去重）；三方 md5 01641ab13b9ede06ec2bc4a617456a32 一致 rv=0。FTM: __cpp_lib_filesystem=201703L 三方一致。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒。
