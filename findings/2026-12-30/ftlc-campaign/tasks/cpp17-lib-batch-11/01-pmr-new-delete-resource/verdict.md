# 01-pmr-new-delete-resource — 支持

**Feature**: std::pmr::new_delete_resource
**Paper**: P0220R1 (Polymorphic memory resources)

## 为什么引入（why）
引入动机：C++17 的多态内存资源框架（[mem.res.global]）需要一个默认的、用全局 operator new/delete 的 memory_resource 作为 default resource 与上游兜底。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/new_delete_resource.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/mem.res.global.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/mem.res.class.html

## 穿透性用例（case.cpp）
case.cpp：单例身份 (两次调用同指针)、4x4 (size, alignment) 分配/释放矩阵逐字节可写且对齐(size%al==0)、is_equal 自反/heterogeneous 恒等 (nd.is_equal(orr)=0)、noexcept 静态断言。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5 均 cc=0 run=0，stdout md5 c93aef647b21 相同。

**Verdict: 支持** — 三方编译/运行/输出完全一致。
