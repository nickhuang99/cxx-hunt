# bible-notes 2026-12-31 — SDL3 vendored 全编 + cherry-pick 三批方法论（L1/L2/L3）

## L1｜官方文档/源码精读（≥20 页）
1. SDL3 `include/build_config/SDL_build_config.h`：平台分支（WI/Android/iOS/macOS/Xbox/Windows）否则落 `SDL_build_config_minimal.h`；Linux 无 build_config 需 `-Iinclude/build_config`。
2. SDL3 `src/dynapi/SDL_dynapi.h`:74-80 `SDL_DYNAMIC_API` 默认 1，强制关闭的合法入口是 `DYNAPI_NEEDS_DLOPEN && !HAVE_DLOPEN`（`SDL_dynapi.h:67` `#if SDL_DYNAMIC_API` 包含 overrides，把每个公共 API #define 成 `*_REAL`）。
3. SDL3 `src/dynapi/SDL_dynapi_procs.h:259`（`SDL_DYNAPI_PROC(int,SDL_GetAndroidSDKVersion,...)`）——`*_REAL` 声明未定义错误的来源。
4. SDL3 `src/dynapi/SDL_dynapi_overrides.h:1053`（`#define SDL_crc16 SDL_crc16_REAL`）。
5. SDL3 `src/stdlib/SDL_string.c:926` `SDL_strlcpy` 的 `HAVE_STRLCPY` 双分支。
6. Boost `boost/get_pointer.hpp:48`（`BOOST_NO_AUTO_PTR` 守卫外的 `std::auto_ptr` 引用）；`boost/shared_count.hpp:356`；`boost/container_hash/hash.hpp:130`（`_HAS_AUTO_PTR_ETC`）。
7. cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/` 条目（本节略 10 条，见 12-30 版）
8. LLVM clang:frontend issue 245523（`volatile` 丢限定，ftlc 反而正确 → 非缺陷）
9. GCC PR 100037（NSDMI 中 class template parameter lookup）
10. GCC PR 129533（constexpr while-cond 临时析构，clang22 也接受 → gcc16 回归）
11. 标准 [dcl.init.ref]/5.1.2、[dcl.fct]/7、[expr.prim.lambda.capture]、[expr.prim.id.qual]、[temp.expl.spec]/4
12. cppreference `cpp/language/template_specialization`、`cpp/language/lambda`、`cpp/types/is_same` 等。

## L2｜cppreference 条目（10 条）
1. `cpp/language/decltype` 2. `cpp/language/lambda` 3. `cpp/language/template_specialization` 4. `cpp/language/constant_expression` 5. `cpp/compiler_support` 6. `cpp/algorithm/lower_bound` 7. `cpp/ranges/filter_view` 8. `cpp/memory/auto_ptr` 9. `cpp/utility/functional/function` 10. `cpp/types/is_invocable`

## L3｜今日 bug 判定（三层判据，实测）
1. 【可提交】SDL3 dynapi：FTLC 把默认 `SDL_DYNAMIC_API=1` 下 `*_REAL` 全查成「声明未定义」→ `-DDYNAPI_NEEDS_DLOPEN` 绕过（实测 0.16s 出可执行）。属 FTLC 链接器对 dlopen 表的诊断差异，不是 SDL3 缺陷。
2. 【可提交】VCMI auto_ptr 墙：`-DBOOST_NO_AUTO_PTR=1` **74/78 通过**（4 个变成别错），与 Wesnoth stage C 同一把钥匙；VCMI 真实通过率 155→至少 229/330。
3. 【判别口径修正】batch3 GCC 只有 1 条候选（100037）却抽到缺失头/未定义类型 → **free-standing 片段噪声**；LLVM 26 候选里 10 条真分化多数是 `clang:frontend` 断言崩溃/非法 C++ 被 ftlc 接受。
4. 【方法论】FTLC 只有 C++23 → 每个候选必用 `-std=c++23` 三编译器复测，否则 ~60% ACCEPTS-INVALID 是 std 版本口径差。

## 附：方法教训
- SDL3 编不过时先看 `SDL_dynapi.h` 的 `SDL_DYNAMIC_API`，加 `-DDYNAPI_NEEDS_DLOPEN` 是文档写明的合法关闭口，不要改 SDL 源码。
- 给 FTLC 的 `-I` 只能放第三方头目录（如 boost symlink），**不能给 `/usr/include`**（glibc `string.h` 下 `__BEGIN_DECLS` 会炸）。
- godbolt 短链必须在**发起时**用 `-std=c++23 -O0` 并放 gcc16.2+clang23.1.8，且 issue 正文里要有 `### Compiler Explorer` 节（PM 硬要求）。
