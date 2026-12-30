# 15-canonical-weakly-canonical

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::canonical / weakly_canonical`
- paper/DR: P0218R1 / LWG 2956
- 为什么引入: canonical 解析符号链接并规范化到绝对存在路径；weakly_canonical 对存在前缀 canonical、不存在后缀按词法拼接（LWG 2956 去掉 spurious base 参数）。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/canonical.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.canonical.html

## 实测用例（case.cpp）

canonical(d/sub/../link) 解析成 cwd/d/f.txt、缺失路径与空路径置 ec + 返回空、weakly_canonical 混合存在/不存在、weakly_canonical(link)==canonical、(空)=空。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='canon ec=0 abs=1 tail=f.txt\ncanon_resolved=1\ncanon_missing_ec=1 empty=1\ncanon_empty_ec=1 empty=1\nweak ec=0 abs=1 tail=q.txt\nweak_prefix=1\nweak_exist=1 ec=0\nweak_empty=1 ec=0\n' md5=a5ca2aab09d0
clang cc=0 run=0 stdout='canon ec=0 abs=1 tail=f.txt\ncanon_resolved=1\ncanon_missing_ec=1 empty=1\ncanon_empty_ec=1 empty=1\nweak ec=0 abs=1 tail=q.txt\nweak_prefix=1\nweak_exist=1 ec=0\nweak_empty=1 ec=0\n' md5=a5ca2aab09d0
ftlc  cc=0 run=0 stdout='canon ec=0 abs=1 tail=f.txt\ncanon_resolved=1\ncanon_missing_ec=1 empty=1\ncanon_empty_ec=1 empty=1\nweak ec=0 abs=1 tail=q.txt\nweak_prefix=1\nweak_exist=1 ec=0\nweak_empty=1 ec=0\n' md5=a5ca2aab09d0
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 a5ca2aab09d0。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
