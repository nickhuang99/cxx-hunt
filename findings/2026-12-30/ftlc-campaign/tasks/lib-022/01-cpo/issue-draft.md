# issue-draft — standard library/cpo（ranges CPO 定制分派）

状态：**NOT a new issue** — 命中已知 open issue #1056（rysana-os/ftlc）
（标题："C++23: ranges ignores iterator customization value categories, mishandles size ADL and permits invalid sized subrange construction"）。
版本：ftlc 0.5.5 (x64-linux)。flags: `-std=c++20 -O0`。

## 缺陷 1 — 已知 #1056 第 1 节：iter_move 的 ADL 重载值范畴丢失
repro_min.cpp:
```cpp
#include <iterator>
#include <cstdio>
struct I {
  int value = 7;
  const int& operator*() const { return value; }
  friend int iter_move(I&) { return 1; }
  friend int iter_move(const I&) { return 2; }
  friend int iter_move(I&&) { return 3; }
};
int main() {
  I i; const I c;
  printf("move=%d %d %d\n", std::ranges::iter_move(i), std::ranges::iter_move(c), std::ranges::iter_move(I{}));
  return 0;
}
```
实测（-std=c++20 -O0）：
- gcc   ：`move=1 2 3`
- clang ：`move=1 2 3`
- ftlc  ：`move=2 2 2`（三个值范畴都走 const 重载）

## 缺陷 2 — 已知 #1056 第 2 节：iter_swap 的 ADL 定制走错重载
repro_swap.cpp 见同目录；实测：
- gcc/clang：`swap=102 1`（调用 mut 重载）
- ftlc     ：`swap=2 1`（调用 const 重载）

## 依据
cppreference `ranges/cpo.html`：[customization point object] 要求 CPO 把原表达式的值范畴原样转发给 ADL 定制；
ISO [range.cust] / N4950 [iterator.cust.move] p2、[iterator.cust.swap]。三个重载都满足 constraints，
ftlc 的调用应选 `I&`/`I&&` 重载；swappable 的 JD 定制同理。

## 另附（noise 级 candidate，未开 issue）
`std::ranges::iter_swap` 对不满足 `indirectly_readable` 的非迭代器类型 `NoReadable`，
gcc/clang 在 requires 下返回 0，ftlc 也返回 0（两者一致，无 DIFF）；但直接调用时 ftlc 接受（cc=0）
而 gcc/clang 拒绝（cc=1）——见 probe `p01_iter_swap_no_readable`（/tmp 实验，非本目录）。
#1056 第 3 节（size ADL / sized subrange）亦与本页 cpo 相关但本 case 未覆盖该分支。

查重见 `dedup-search.txt`；完整结果见 `result.txt`。
