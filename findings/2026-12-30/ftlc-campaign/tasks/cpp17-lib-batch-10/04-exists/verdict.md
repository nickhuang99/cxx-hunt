# 04-exists

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::exists`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 判断路径是否存在，区分「悬空符号链接」与「存在」，替代 access/F_OK

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/exists.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

exists(path) 对文件、目录、有效符号链接为 true，对悬空符号链接为 false（status 跟不过去），空 path 为 false；exists(file_status) 与 exists(symlink_status) 重载一致；ec 重载对不存在项 ec 保持 0

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='file=1 dir=1\nsym_ok=1 sym_dangling=0 status_dangling=0\nmissing=0 empty=0\nec_clear=0 ec=0\nstatus_overload=1 not_found=0\nsymstat_overload=1\n' md5=2dfe6da69688
clang cc=0 run=0 stdout='file=1 dir=1\nsym_ok=1 sym_dangling=0 status_dangling=0\nmissing=0 empty=0\nec_clear=0 ec=0\nstatus_overload=1 not_found=0\nsymstat_overload=1\n' md5=2dfe6da69688
ftlc  cc=0 run=0 stdout='file=1 dir=1\nsym_ok=1 sym_dangling=0 status_dangling=0\nmissing=0 empty=0\nec_clear=0 ec=0\nstatus_overload=1 not_found=0\nsymstat_overload=1\n' md5=2dfe6da69688
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=2dfe6da69688（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。
