# 11-remove-remove_all

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::remove / remove_all`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 标准化 POSIX remove/unlink/rmdir 与递归删除（remove_all 返回删除项数）

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/remove.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

remove 删文件返回 true；再删返回 false 且 ec 不置位；非空目录 remove 失败置 ec；remove_all 删整棵树返回 5、空路径重调返回 0；删符号链接不伤目标；删空目录返回 true

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='remove=1 gone=1\nremove_again=0 ec=0\nrm_nonempty_dir=0 ec_ok=1\nremove_all=5 gone=1 ec=0\nremove_all_missing=0\nrm_empty_dir=1 gone=1\nthrew=0\nsym_gone=1 target_alive=1\n' md5=724783035005
clang cc=0 run=0 stdout='remove=1 gone=1\nremove_again=0 ec=0\nrm_nonempty_dir=0 ec_ok=1\nremove_all=5 gone=1 ec=0\nremove_all_missing=0\nrm_empty_dir=1 gone=1\nthrew=0\nsym_gone=1 target_alive=1\n' md5=724783035005
ftlc  cc=0 run=0 stdout='remove=1 gone=1\nremove_again=0 ec=0\nrm_nonempty_dir=0 ec_ok=1\nremove_all=5 gone=1 ec=0\nremove_all_missing=0\nrm_empty_dir=1 gone=1\nthrew=0\nsym_gone=1 target_alive=1\n' md5=724783035005
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=724783035005（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。

## 补充探针（证据 probes/p_remove_all_symlink.cpp）

三方 cc=0 run=0 同 md5 286f0833e24b：remove_all(目录符号链接) 只删链接 n=1，目标目录及其内容完好。
