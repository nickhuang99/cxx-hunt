# p2944r3-reference-wrapper-comparisons — Comparisons for std::reference_wrapper, and constraints for comparisons of pair/tuple/optional/variant

**判定：支持**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/reference_wrapper/operator_cmp.html; ISO [refwrap.comparisons]/[pair.syn]
- **为什么引入**：reference_wrapper<T> becomes comparable (==, <, <=>, with T and other reference_wrappers) so pair/tuple/optional/variant holding them can be compared.
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp: ref==ref, ref<ref, ref==1, <=>, pair<ref,int>, tuple<ref>, optional<ref>, variant<ref,int>. All 3 compilers cc=0 run_rc=0 identical md5 1640a80faae60be6a212f8f72d5caa91 (0 1 1|1 0|1 0|0 1|0 1|0 1).
- **备注**：gcc==clang==ftlc identical. __cpp_lib_reference_wrapper missing in ftlc vs 202403L gcc → known #701.
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
