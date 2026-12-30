# 09-new-delete-resource — 支持

**Feature**: new_delete_resource (global default-resource 管线)
**Paper**: P0220R1 (Polymorphic memory resources)

## 为什么引入（why）
引入动机：全局默认资源与 set/get_default_resource 的往返是 pmr 的入口点（[mem.res.global]）；本页与 01 同页，此处测全局管线与 polymorphic_allocator 的交互。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/new_delete_resource.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/mem.res.global.html

## 穿透性用例（case.cpp）
case.cpp：get_default_resource()==new_delete_resource()、set_default_resource(null) 返回旧值、get 回读、恢复、allocate 100B 写入回读、monotonic_buffer_resource 以上游接 default、polymorphic_allocator<double> allocate/construct/resource()==nd。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
三方 cc=0 run=0 md5 f9f4bc424b08 相同。

**Verdict: 支持** — 三方编译/运行/输出完全一致。
