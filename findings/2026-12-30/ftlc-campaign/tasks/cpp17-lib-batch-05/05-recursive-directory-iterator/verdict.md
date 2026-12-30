# 05-recursive-directory-iterator

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::recursive_directory_iterator`
- paper/DR: P0218R1
- 为什么引入: 递归遍历目录树：depth()/recursion_pending()/disable_recursion_pending()/pop() 控制下探。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/recursive_directory_iterator.html
- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/recursive_directory_iterator/depth.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.class.rec.dir.itr.html

## 实测用例（case.cpp）

递归遍历 r/a/b/deep.txt 校验 depth@路径、disable_recursion_pending 剪枝 visited=2、pop() 1->0、缺失目录置 ec。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='a/b/deep.txt@2F\na/b@1D\na/mid.txt@1F\na@0D\ntop.txt@0F\nat_a depth=0 pending=0\nvisited=2\npop=1->0\nbad ec=1\n' md5=64509a744419
clang cc=0 run=0 stdout='a/b/deep.txt@2F\na/b@1D\na/mid.txt@1F\na@0D\ntop.txt@0F\nat_a depth=0 pending=0\nvisited=2\npop=1->0\nbad ec=1\n' md5=64509a744419
ftlc  cc=0 run=0 stdout='a/b/deep.txt@2F\na/b@1D\na/mid.txt@1F\na@0D\ntop.txt@0F\nat_a depth=0 pending=0\nvisited=2\npop=1->0\nbad ec=1\n' md5=64509a744419
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 64509a744419（首版 case 误把 depth() 写到 directory_entry 上、三方同拒，已改为 iterator 的 depth() 重跑）。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
