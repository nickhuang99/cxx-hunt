# 04-directory-iterator

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::directory_iterator`
- paper/DR: P0218R1
- 为什么引入: 遍历目录项的 InputIterator；error_code 构造 + 默认构造为 end 哨兵。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/directory_iterator.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.class.directory.iterator.html

## 实测用例（case.cpp）

遍历文件/子目录、排序后输出、range-for、空目录 at_end、缺失目录置 ec、拷贝相等、非递归不多报 sub。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='a.txt\nb.txt\nc.log\nsub\ncnt=4\nempty_dir at_end=1 ec=0\nbad ec=1 at_end=1\ncopy_equal=1\nhas_sub=1\n' md5=0b59b39aa6ac
clang cc=0 run=0 stdout='a.txt\nb.txt\nc.log\nsub\ncnt=4\nempty_dir at_end=1 ec=0\nbad ec=1 at_end=1\ncopy_equal=1\nhas_sub=1\n' md5=0b59b39aa6ac
ftlc  cc=0 run=0 stdout='a.txt\nb.txt\nc.log\nsub\ncnt=4\nempty_dir at_end=1 ec=0\nbad ec=1 at_end=1\ncopy_equal=1\nhas_sub=1\n' md5=0b59b39aa6ac
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 0b59b39aa6ac。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
