# 20-create-directory-create-directories

## 判定

**支持**

## feature / 为什么引入（why）

- feature: `std::filesystem::create_directory / create_directories`
- paper/DR: P0218R1 / P1164R1 / LWG 2935, LWG 3014
- 为什么引入: create_directory 建单个目录（父必须存在，已存在返回 false 不报错，存在非目录文件报错 per P1164R1/LWG 2935）；create_directories 逐元素建整条路径。

## 文档（本地 cppreference 镜像 + ISO 草案）

- /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/create_directory.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.create.directory.html
- /mnt/sda3/diabloforum/cxx-2026-12-02/fs.op.create.directories.html

## 实测用例（case.cpp）

create_directory 新建/重复/嵌套父缺失/在常规文件上/空路径、create_directories 全路径/再调 false/经过文件、带 attributes 的 create_directory 重载。

## 三方结果（-std=c++17 -O0）

```
## case.cpp
gcc   cc=0 run=0 stdout='a=1 b=0 ec=0 isdir=1\nnested=0 ec=1\nparents=1 again=0 ec=0 isdir=1\nonfile=0 ec=1\nthroughfile=0 ec=1\nattrs=1 ec=0 isdir=1\nempty=0 ec=1\n' md5=aed77bd41e72
clang cc=0 run=0 stdout='a=1 b=0 ec=0 isdir=1\nnested=0 ec=1\nparents=1 again=0 ec=0 isdir=1\nonfile=0 ec=1\nthroughfile=0 ec=1\nattrs=1 ec=0 isdir=1\nempty=0 ec=1\n' md5=aed77bd41e72
ftlc  cc=0 run=0 stdout='a=1 b=0 ec=0 isdir=1\nnested=0 ec=1\nparents=1 again=0 ec=0 isdir=1\nonfile=0 ec=1\nthroughfile=0 ec=1\nattrs=1 ec=0 isdir=1\nempty=0 ec=1\n' md5=aed77bd41e72

## probe_empty.cpp
gcc   cc=0 run=0 stdout='empty_directories=0 ec=22\nempty_directory=0 ec_nonzero=1\n' md5=9383f8ea7e91
clang cc=0 run=0 stdout='empty_directories=0 ec=22\nempty_directory=0 ec_nonzero=1\n' md5=9383f8ea7e91
ftlc  cc=0 run=0 stdout='empty_directories=0 ec=0\nempty_directory=0 ec_nonzero=1\n' md5=6200105aecb9
```

## 判定依据 / 探针

case.cpp 三方 cc=0 run=0 同输出 md5 aed77bd41e72。探针 probe_empty.cpp: create_directories("") 空路径 gcc=clang 置 ec=22(EINVAL)、ftlc 返回 false 且 ec=0；标准 [fs.op.create.directories] 只说对 p 的每个不存在元素调 create_directory，未规定空路径的 error_code → ISO 沉默角，不算 DIFF，仅记录（case.cpp 已不含该行）。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒，每编译器独立运行 cwd。FTM: __cpp_lib_filesystem=201703L 三方一致。
