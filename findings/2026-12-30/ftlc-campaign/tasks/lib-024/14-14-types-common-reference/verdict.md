# 14-14-types-common-reference — std::common_reference

**判定：DIFF**

- **规范**：P0898R3；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++20 -O0
- **实测**：gcc cc=1 / clang cc=1 / ftlc cc=0 ; run_same=n/a
  - gcc err: `/mnt/sda1/gccdev/install/include/c++/16.2.0/type_traits:4291:11: error: no type named 'type' in 'struct std::common_reference<A, B>'`
  - clang err: `/mnt/sda1/gccdev/install/include/c++/16.2.0/type_traits:4291:5: error: no type named 'type' in 'std::common_reference<A, B>'`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：[page types/common_reference] type trait common_reference：正例（int&/const int& → const int&，int/double → double，int&/int&& → const int&，int/long → long）三方同输出；负例 common_reference_t<A,B>（两个无关标准布局类，无公共引用类型 → common_reference<A,B> 无 type）gcc/clang 拒绝、ftlc 接受并得到占位类型 → DIFF（同 #731 common_type_t 家族，见 repro_min.cpp / dedup-search.txt）
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-dy4p_cxl
