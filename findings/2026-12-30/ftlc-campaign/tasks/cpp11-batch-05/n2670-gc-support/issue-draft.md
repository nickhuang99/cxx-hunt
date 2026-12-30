# issue-draft — N2670 GC library support (<memory> dynamic safety API missing in ftlc)

状态：**草案**（HP 复核后才提 issue）。dedup: 5 个关键词 0 命中（见 dedup.txt）。

## Version
ftlc 0.5.5 (x64-linux) — sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7（源码 HEAD 04df8fc49ed8）

## Command
```
FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++11 -O0 min_repro.cpp -o a.out
```

## Source (min_repro.cpp)
```cpp
#include <memory>
int main() { std::declare_reachable(0); }
```

## Expected
C++11 [util.dynamic.safety] (`<memory>`) declares `std::pointer_safety`, `std::get_pointer_safety`,
`std::declare_reachable`, `std::undeclare_reachable`, `std::declare_no_pointers`,
`std::undeclare_no_pointers`. 无 GC 实现提供 no-op 定义（gcc 16.2.0 / clang 23.1.7 都 cc=0 并运行）。
- gcc 16.2.0 -std=c++11 -O0: cc=0, run=0 (`ptr_safety=0 ok=1 val=7`)
- clang 23.1.7 -std=c++11 -O0 (-isystem /usr/include/c++/11 ... -lstdc++): cc=0, run=0 同上，输出逐字节一致

## Got
`cc=1`:
```
min_repro.cpp:2:14: error: use of undeclared identifier 'declare_reachable'
```
（case.cpp 里 5 个符号全报 undeclared：declare_reachable / undeclare_reachable /
declare_no_pointers / undeclare_no_pointers / pointer_safety；get_pointer_safety 同样缺。）

## Root cause / note
ftlc 内嵌库镜像的 `<memory>` 没有 [util.dynamic.safety] 这一节（源码 HEAD 04df8fc src/rt/prelude 下
grep pointer_safety/declare_reachable 0 命中）。注意：ftlc 以 C++23 编译（issue #16 comment:
"By design: FTLC compiles C++ as C++23 today"），而 C++23 经 P2186R2 **删除**了 GC API，所以这是一条
「ftlc 按 C++23 语义处理、但 C++11 用户被拒」的合法边界案例——记 DIFF（gcc/clang 在 -std=c++11 接受，
ftlc 拒）并在 note 里标注与 P2186R2 / issue #16 的关系，由 HP 决定是否提 issue。P2186R2 本身在 C++23
批次的 p2186r2-remove-gc 已判「支持」。

## 标准引用
- C++11 [util.dynamic.safety]（ISO C++11 第 20.6.4 节；本机 cxx-2026-12-02 草案是 C++23 之后、该节已删除，故无对应 html）
- cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory.html`（Garbage collection support (until C++23)）；`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/gc/{declare_reachable,undeclare_reachable,declare_no_pointers,undeclare_no_pointers,get_pointer_safety,pointer_safety}.html`。
- P2186R2 Removing Garbage Collection Support（C++23 删除）→ 本地 `cpp/compiler_support/23.html`
