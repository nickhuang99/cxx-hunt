# 18-time-zone-link-operator-cmp — std::chrono::time_zone_link::operator cmp

**判定：ftlc-unsupported**

- **规范**：C++20；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++20 -O0
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=1 ; run_same=n/a
  - gcc run=0 md5=d9ab75efdf9da3b654bc704d1846bb64 ; clang run=0 md5=d9ab75efdf9da3b654bc704d1846bb64 ; ftlc run=None md5=None
  - ftlc err: `tasks/lib-032/18-time-zone-link-operator-cmp/case.cpp:5:20: error: FTLC does not support a time-zone database (time zones other than UTC)`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：time_zone_link 比较（等价 link 名）
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-sjm66gxd

## 备注

- ftlc documented limitation: no tzdb (get_tzdb unsupported); gcc/clang run 151 links same md5 (no issue)
