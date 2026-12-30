# 15-status-symlink_status

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::status / symlink_status`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 标准化 POSIX stat/lstat 为 file_status，status 跟随符号链接、symlink_status 不跟随

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/status.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

status 区分 regular/directory/symlink（跟随链接），symlink_status 对符号链接返回 symlink；悬空链接 status=not_found、symlink_status=symlink；缺失 status=not_found 且 ec=2、status_known=1；file_status 谓词与 permissions 一致

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='f=regular d=directory\ns_status=regular s_symstat=symlink\ndangling_status=not_found dangling_symstat=symlink\nmissing=not_found ec=2 known=1\nis_dir=1 is_reg=1 is_sym=1\nperms_not_unknown=1\n' md5=145feda5a947
clang cc=0 run=0 stdout='f=regular d=directory\ns_status=regular s_symstat=symlink\ndangling_status=not_found dangling_symstat=symlink\nmissing=not_found ec=2 known=1\nis_dir=1 is_reg=1 is_sym=1\nperms_not_unknown=1\n' md5=145feda5a947
ftlc  cc=0 run=0 stdout='f=regular d=directory\ns_status=regular s_symstat=symlink\ndangling_status=not_found dangling_symstat=symlink\nmissing=not_found ec=2 known=1\nis_dir=1 is_reg=1 is_sym=1\nperms_not_unknown=1\n' md5=145feda5a947
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=145feda5a947（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。
