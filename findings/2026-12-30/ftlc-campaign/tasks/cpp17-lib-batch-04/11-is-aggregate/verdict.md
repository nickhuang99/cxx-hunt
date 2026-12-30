# 11-is-aggregate

## 判定

**DIFF**

## 为什么引入（why）

LWG2911 于 C++17 引入 std::is_aggregate<T>，动机是让模板代码判断类型是否为聚合体；C++17 起聚合体定义放宽（允许 public 基类与默认成员初始化器），但要求「无用户提供的、显式的或继承的构造函数」。

## 文档（本地 cppreference 镜像）

cppreference: types/is_aggregate.html（CP root: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO [dcl.init.aggr]/1；gcc 16.2.0 与 clang 23.1.7 结果一致

## 实测

case.cpp 主用例三方一致输出 agg=1 nod=0 empty=1 arr=1（md5 ca388f3b4e63c87e758829331eee15cf）。但 DIFF：struct D { int x; D() = default; }; static_assert(std::is_aggregate<D>::value);（min_is_aggregate_defaulted_ctor.cpp）gcc_cc=0 clang_cc=0（clang 换 gcc16 头也 cc=0），ftlc_cc=1 static assertion failed；probe_edge.cpp 同款 D()=default 与 H{~H()=default;} 在 ftlc 失败（ftlc 报 L17 失败），两处同时漏判。根因：/tmp/rysana-os-ftlc-04df8fc/src/front/sema_templates.cpp:10858 r = aggregate_class(t->sd) && !is_init_list(t); 且 aggregate_class 10875 起对 sd->methods 中任何 is_ctor 都 r &= !m->is_ctor；首次声明即 =default 的构造函数是 trivial、非 user-provided，按 C++17 [dcl.init.aggr] 仍应为聚合体（gcc/clang 都 1）。c++17/c++20/c++23 三标准下 ftlc 全 cc=1（特性缺失而非标准模式）。FTM: __cpp_lib_is_aggregate=201703L 三方都有。GitHub 查重：repo:rysana-os/ftlc is_aggregate -> total=3 (#1120/#205/#169 均无关), aggregate defaulted constructor -> total=0, is_aggregate defaulted -> 0, is_aggregate user-provided constructor -> 0, type_traits is_aggregate -> 0（另 is_aggregate builtin 一次请求撞匿名限流）。→ 无重复，见 issue-draft.md。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒。
