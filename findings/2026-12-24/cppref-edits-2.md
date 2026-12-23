# cppreference edits 2026-12-24 (HP, Nickhuang99 account)

## 1. cpp/error/make_exception_ptr — added a second Example (revid 192618)
- Operator asked for a user-defined exception example (derived from std::runtime_error, multi-catch).
- Kept the original example; appended a second one:
  `struct FileError : std::runtime_error` → make_exception_ptr(FileError(...)) → catch (const FileError&)
  then a plain std::runtime_error → catch (const std::exception&).
- Local verification: GCC 11.4 / 16.2, Clang 14 / 17 all compile and print:
  `FileError: cannot open file` then `std::exception: stored error`.

## 2. cpp/memory/assume_aligned — extended the Example (revid 192623)
- Standard reference: [ptr.align]/5 (Mandates: N is a power of two), /6 (Precondition: ptr
  points to an object with alignment N), /9 Note: "It is up to the program to ensure that the
  assumption actually holds. The call does not cause the implementation to verify or enforce this."
  (local draft HTML /mnt/sda3/diabloforum/cxx-2026-12-02/ptr.align.html).
- Measured: `std::assume_aligned<64>(buf)` where buf is `alignas(4) float[16]` compiles with rc=0
  on GCC 11.4/16.2 and Clang 14/17 (no diagnostic — the alignment promise is NOT checked).
  `std::assume_aligned<3>(...)` fails to compile on all: static assertion failed
  (`std::has_single_bit(3)` false) — N IS checked at compile time.
- Edit added commented-out counter-example for N=3 and a comment noting the pointer alignment
  precondition is unchecked.

## Tooling note (cppreference gadget)
- The "Run this code" button posts to godbolt:
  POST https://godbolt.org/api/compiler/<id>/compile with
  options.filters.execute=true, executeParameters {args,stdin}, libraries [{id:boost,version:190}].
- Cold-cache runs take 20-60s (mostly boost library download + buildEnvSetupTime); queue time
  itself was ms today. With the execute filter the response carries execResult (stdout/exit code).

## 3. make_exception_ptr revid 192624 — 2nd example built on a pure user-defined hierarchy
Operator: "自定义 exception，不是标准库的". Replaced the std::runtime_error-derived example with:
```
struct AppError : std::exception { const char* what() const noexcept override {...} };
struct FileError : AppError { std::string file; ... };
```
two try blocks with three handlers (FileError → AppError → std::exception).
Verified: GCC 11.4/16.2, Clang 14/17 rc=0, output
`FileError: file error (data.txt)` / `AppError: application error`.

## 4. boost in the godbolt gadget request (measured)
gadget JS: `libraries:(compiler.libs!==undefined)?compiler.libs:[{id:'boost',version:'190'}]`
→ every "Run this code" request carries boost 1.90, so godbolt downloads it:
same g132 -std=c++20 source, cold cache:
- libraries []            → wall 3.0s, buildEnvSetupTime 0
- libraries [boost 1.90]  → wall 19.0s, buildEnvSetupTime 4470ms
The example itself needs neither boost nor C++23 (C++11 suffices; default gadget C++20 g132 passes).
