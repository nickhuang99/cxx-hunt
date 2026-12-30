# HP 验收 · C++26 lib batch-04 (task 01a2c4f9-e9f9-7427-ac50-2d6e8ba21fed, commit 488757b)

- 20 features: 7 支持 / 3 ftlc-unsupported (simd, execution env, constexpr exception types) / 11 DIFF → 其中 p3309r3 是 ftlc 单独实现、gcc/clang 未实现（不是 ftlc 缺陷）
- HP 亲自复现（-std=c++26 -O0，ftlc 0.5.5 / gcc 16.2.0）:
  - 01 philox4x32 缺失: ftlc=1 gcc=0 → **#1352** https://godbolt.org/z/86Pd6a4rf
  - 03 is_virtual_base_of 缺失: ftlc=1 gcc=0 → **#1353** https://godbolt.org/z/T8rfbj3G8
  - 09 cache_latest 缺失: ftlc=1 gcc=0 → **#1354** https://godbolt.org/z/qaTjojd8c
  - 10 expected operator== 无约束: ftlc=1 gcc=0 → **#1355** https://godbolt.org/z/39r186Trn
  - 11 aligned_accessor 缺失: ftlc=1 gcc=0 → **#1356** https://godbolt.org/z/eheqdx3GT
  - 12 is_sufficiently_aligned 缺失: ftlc=1 gcc=0 → **#1357** https://godbolt.org/z/jPrz1fsP1
  - 13 atomic_ref::address 缺失: ftlc=1 gcc=0 → **#1358** https://godbolt.org/z/5fd54qhsx
  - 14 atomic<const int> 被接受: ftlc=0 gcc=1 → **#1359** https://godbolt.org/z/jxMT5cMzv
  - 17 stdckdint/stdbit 缺失: ftlc=1 gcc=0 → **#1360** https://godbolt.org/z/q5MGEn3x1
  - 15 p3309r3 constexpr atomic: ftlc=0 gcc=1 → ftlc 领先实现了 gcc/clang 未实现的 C++26 特性，不是缺陷 → 不提交（可作正向记录）
- 查重: 9 条无精确命中（#781 closed stdbit C 类型题无关）
- 结论: worker 交付真实，9 条新 issue #1352–#1360 关闭本条。
