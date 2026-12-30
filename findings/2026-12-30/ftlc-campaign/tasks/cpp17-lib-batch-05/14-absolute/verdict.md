# 14-absolute

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::absolute`
- paper/DR: P0218R1
- 为什么引入: 按当前工作目录把相对路径补成绝对路径（纯词法，不规范化 ..）。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/absolute.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.absolute.html

## 实测用例（case.cpp）

current_path 绝对、absolute(相对) 前缀=cwd 且 filename 保留、已是绝对原样、保留 .. 而 lexically_normal 消掉（输出把 cwd 折成 <cwd> 使三方可比）、空路径、根目录 / 与 /.. 保留。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='cwd_abs=1 ec=0\nec=0 abs=1 prefix_cwd=1 tail=file.txt\nkeep=/tmp/x/y ec=0\nkeeps_dotdot=1\nnormalized=<cwd>/b\nempty_eq_cwd=0\nroot=/ ec=0\nrootdotdot=/..\n' md5=5de0ab765651
clang cc=0 run=0 stdout='cwd_abs=1 ec=0\nec=0 abs=1 prefix_cwd=1 tail=file.txt\nkeep=/tmp/x/y ec=0\nkeeps_dotdot=1\nnormalized=<cwd>/b\nempty_eq_cwd=0\nroot=/ ec=0\nrootdotdot=/..\n' md5=5de0ab765651
ftlc  cc=0 run=0 stdout='cwd_abs=1 ec=0\nec=0 abs=1 prefix_cwd=1 tail=file.txt\nkeep=/tmp/x/y ec=0\nkeeps_dotdot=1\nnormalized=<cwd>/b\nempty_eq_cwd=0\nroot=/ ec=0\nrootdotdot=/..\n' md5=5de0ab765651
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 5de0ab765651（首版输出含各编译器不同 cwd，改写为 <cwd> 占位后同 md5）。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
