# 05-constexpr-chrono

## 判定

**支持**

## 为什么引入（why）

P0505R0 把 chrono::duration / time_point 的成员函数（运算符、duration_cast、count、min/max/zero、time_since_epoch）标为 constexpr，动机是让时间常量与转换能在编译期求值。

## 文档（本地 cppreference 镜像）

cppreference: chrono/duration.html, chrono/time_point.html（CP root: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）

## 实测

case.cpp: constexpr duration 相加、duration_cast<milliseconds>、截断 duration_cast<seconds>(1500ms)=1、max/min/zero、time_point 加减与比较、time_since_epoch 全在 static_assert 编译期通过；运行时 -duration 输出三方一致 md5 c250a73b9ed696db0546c84b57c315a6。probe_ops.cpp: +,-,负号,%,比较,scalar 乘除,duration_cast 负数截断 -1,duration<double> min/max,time_point min/max 均 constexpr，三方 md5 3825a3a82cfd21e5b0f99053e4ccc239。FTM: __cpp_lib_chrono gcc/clang=201611L，ftlc=201907L（值更高；FTM 值差异按 known #701 不报）。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒。
