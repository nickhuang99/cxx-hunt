# 03-current_path

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::current_path`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 用路径对象读写进程当前工作目录，替代 getcwd/chdir

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/current_path.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

current_path() 返回绝对路径；current_path(p) 切换成功；缺失目录或常规文件作 p 置 ec 且 cwd 不变；无 ec 重载抛 filesystem_error；恢复原 cwd 成功

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='abs=1\nchdir_ok=1\nmissing_ec=1 unchanged=1\nmissing_threw=1\nfile_ec=1\nrestore=1\n' md5=e7ea89262c2d
clang cc=0 run=0 stdout='abs=1\nchdir_ok=1\nmissing_ec=1 unchanged=1\nmissing_threw=1\nfile_ec=1\nrestore=1\n' md5=e7ea89262c2d
ftlc  cc=0 run=0 stdout='abs=1\nchdir_ok=1\nmissing_ec=1 unchanged=1\nmissing_threw=1\nfile_ec=1\nrestore=1\n' md5=e7ea89262c2d
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=e7ea89262c2d（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。
