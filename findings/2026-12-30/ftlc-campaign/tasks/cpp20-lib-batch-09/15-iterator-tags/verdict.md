# 15-iterator-tags — input_iterator_tag / output_iterator_tag / forward_iterator_tag / bidirectional_iterator_tag / random_access_iterator_tag / contiguous_iterator_tag

**判定：支持**

- **feature**：input_iterator_tag / output_iterator_tag / forward_iterator_tag / bidirectional_iterator_tag / random_access_iterator_tag / contiguous_iterator_tag · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/iterator_tags
- **规范**：cppreference 本地 `cppreference cpp/iterator/iterator_tags.html；ISO [iterator.tags]`
- **为什么引入**：C++20 新增 contiguous_iterator_tag（继承自 random_access_iterator_tag）；迭代器标签的 is_base_of 继承链是 ranges 算法分派的依据。
- **用例**：`case.cpp` — is_base_of checks on tag hierarchy; static_assert on contiguous -> random_access chain
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `c_ra=1 c_bid=1 c_fwd=1 c_in=1 c_out=0 | ra_bid=1 bid_fwd=1 fwd_in=1 | out_in=0 | same=1|` md5 aa311e3e8104e1282b2db76e590c864f；ftlc out `c_ra=1 c_bid=1 c_fwd=1 c_in=1 c_out=0 | ra_bid=1 bid_fwd=1 fwd_in=1 | out_in=0 | same=1|` md5 aa311e3e8104e1282b2db76e590c864f
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
