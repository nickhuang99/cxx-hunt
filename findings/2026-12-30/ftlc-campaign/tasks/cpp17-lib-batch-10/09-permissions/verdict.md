# 09-permissions

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::permissions`
- paper: P0218R1（<filesystem> 进入 C++17 标准库）
- 为什么引入: 把 POSIX chmod 的权限位读写标准化为 perms + perm_options（replace/add/remove）

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/permissions.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.*.html（ISO 草案 C++17 [fs.op.*]）

## 实测用例（case.cpp）

permissions replace 到 0600（与 POSIX stat st_mode==0600 互相印证）、add owner_exec、remove 还原三态均正确；缺失路径 ec 置位且抛重载生效

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='readable=1\nreplace_ec=0\nis_0600=1\nposix_mode_600=1\nadd_exec=1 ec=0\nrm_exec=1\nmissing_ec=1\nthrew=1\n' md5=a33697ab1742
clang cc=0 run=0 stdout='readable=1\nreplace_ec=0\nis_0600=1\nposix_mode_600=1\nadd_exec=1 ec=0\nrm_exec=1\nmissing_ec=1\nthrew=1\n' md5=a33697ab1742
ftlc  cc=0 run=0 stdout='readable=1\nreplace_ec=0\nis_0600=1\nposix_mode_600=1\nadd_exec=1 ec=0\nrm_exec=1\nmissing_ec=1\nthrew=1\n' md5=a33697ab1742
```

## 判定依据

case.cpp 三方 cc=0 run=0 同输出 md5=a33697ab1742（gcc 16.2.0 = clang 23.1.7 = ftlc 0.5.5）。
无 DIFF；无需最小复现 / 查重 / issue-draft。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致（clang 展开为 201703，数值相同）。

## 补充探针（证据 probes/p_perms_extra.cpp）

三方 cc=0 run=0 同 md5 faf9fb60f2a5：perms::all replace→0777；group_write|others_exec remove→756；perms::none；缺失路径 add 置 ec。
