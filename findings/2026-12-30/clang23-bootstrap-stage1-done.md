# Clang 23.1.7 纯 bootstrap：stage1 完成（2026-12-29 22:33 → 12-30 00:11）

## 目录
/mnt/sda2/clangdev/clang-bootstrap/{build,install,log}；源码 /mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src

## stage1（系统 gcc-11 引导）
- configure（06:02 起先带 runtimes，后改）：`cmake -S .../llvm -B build/stage1 -G Ninja -DCMAKE_BUILD_TYPE=Release -DLLVM_ENABLE_ASSERTIONS=ON -DCMAKE_C_COMPILER=/usr/bin/gcc -DCMAKE_CXX_COMPILER=/usr/bin/g++ -DLLVM_ENABLE_PROJECTS=clang -DLLVM_ENABLE_RUNTIMES="" -DLLVM_TARGETS_TO_BUILD=X86 -DLLVM_BUILD_TESTS=ON -DCLANG_INCLUDE_TESTS=ON -DLLVM_PARALLEL_LINK_JOBS=1`
- **两个坑（踩了并解决）**：
  1) 初次带 `-DLLVM_ENABLE_RUNTIMES="libcxx;libcxxabi;libunwind"` → 编到 4769/5587 时 runtimes 子 configure 失败：`libunwind/src/CMakeLists.txt:95: Compiler doesn't support generation of unwind tables if exception support is disabled. Building libunwind DSO with runtime dependency on C++ ABI library is not supported.`（同批 try_compile CXX_SUPPORTS_FNO_EXCEPTIONS_FLAG/FNO_RTTI/EHSC 等 Failed）→ 去 runtimes 重配 rc=0
  2) `-DCLANG_DEFAULT_RTLIB=compiler-rt` 使 stage1 clang **链接任何程序都要** `libclang_rt.builtins.a`（未建）→ 清空 `CLANG_DEFAULT_RTLIB`（与 `CLANG_DEFAULT_CXX_STDLIB`）重配后 `ninja -j3` 全过
- 构建：`ninja -j3` 22:33 BUILD_RC=0 + 补编 41 目标 00:11:12 BUILD_RC=0；SMOKE_RC=0（`clang s1.c -o s1 && ./s1`）
- 产物：build/stage1/bin/clang → clang-23（183MB），`clang version 23.1.7`

## stage2（用 stage1 clang 编）
- configure 00:1x rc=0：build/stage2b，CMAKE_C_COMPILER=build/stage1/bin/clang、CMAKE_CXX_COMPILER=stage1/bin/clang++，其余同上（RUNTIMES=""、BUILD_TESTS=ON、PARALLEL_LINK_JOBS=1）
- unit gopi-clang23-bs-stage2 MainPID 3189009 active，5583 目标 -j3，进度 89/5583，日志 log/stage2-build.log
