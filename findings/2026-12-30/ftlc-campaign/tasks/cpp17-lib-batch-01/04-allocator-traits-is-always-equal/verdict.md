# 04-allocator-traits-is-always-equal — 支持

**Feature**: std::allocator_traits::is_always_equal, noexcept cleanups (FTM)* — N4258
**Why introduced**: Lets allocator_traits know whether all instances of an allocator compare equal so containers can skip the equality check (and mark move/swap noexcept), and moves the propagation traits out of the allocator into allocator_traits.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/allocator_traits.html — is_always_equal (since C++17, defaults to is_empty<Alloc>), and std::allocator's is_always_equal = true_type.

## 穿透性用例 (case.cpp)
- allocator_traits<std::allocator<int>>::is_always_equal is true_type; a stateful allocator declaring is_always_equal=false_type gives false; an empty allocator declaring nothing defaults to true (is_empty fallback);
- std::allocator<int>::is_always_equal is true_type;
- allocate() is not noexcept (observed false on all three) while vector move ctor/move assign and vector::swap are noexcept;
- swap of two vectors works and sizes swap.

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `79952d867269c76a72b187c512766b57` |

Stdout (all three): `is_always_equal=1/0/1 alloc_eq=1 move_noexcept=1 swap_noexcept=1 alloc_noexcept=0 swap_size=1/2 md:1`

**Verdict: 支持** — is_always_equal tri-state (true / declared false / defaulted from is_empty), allocator traits and noexcept properties all match; byte-identical output (md5 79952d867269c76a72b187c512766b57).
