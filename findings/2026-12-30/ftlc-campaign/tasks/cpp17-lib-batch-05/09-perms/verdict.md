# 09-perms

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::perms`
- paper/DR: P0218R1
- 为什么引入: 位掩码枚举（BitmaskType）：owner/group/others 的 rwx、set_uid/set_gid/sticky_bit、all/mask/unknown，配合 permissions() 操作文件权限。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/perms.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.enum.perms.html

## 实测用例（case.cpp）

别名 all/owner_all、& | ^ ~ &= |= ^= 位运算、permissions(file, perms, replace) 生效、symlink_status 的 perms::unknown。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='none=1\nalias=1 union_eq=1\nbits=1 1\ncleared=1\nset=1 xor=1\nec=0 applied=1 has_w=1 no_x=1\nsym_perm_unknown=0\nvalue_check=0\n' md5=e0d38d4233b8
clang cc=0 run=0 stdout='none=1\nalias=1 union_eq=1\nbits=1 1\ncleared=1\nset=1 xor=1\nec=0 applied=1 has_w=1 no_x=1\nsym_perm_unknown=0\nvalue_check=0\n' md5=e0d38d4233b8
      warnings[0]: 09-perms/case.cpp:7:50: warning: self-comparison always evaluates to true [-Wtautological-compare]
ftlc  cc=0 run=0 stdout='none=1\nalias=1 union_eq=1\nbits=1 1\ncleared=1\nset=1 xor=1\nec=0 applied=1 has_w=1 no_x=1\nsym_perm_unknown=0\nvalue_check=0\n' md5=e0d38d4233b8
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 e0d38d4233b8（gcc/clang 有 -Wtautological-compare 警告来自 case 自身 `x == x` 自比较，三方输出一致）。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
