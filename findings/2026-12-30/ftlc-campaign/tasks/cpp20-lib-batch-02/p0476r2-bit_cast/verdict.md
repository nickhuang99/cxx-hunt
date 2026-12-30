# p0476r2-bit_cast — 支持

**feature**：std::bit_cast() · **paper**：P0476R2
- **规范/为什么引入**：cppreference `numeric/bit_cast.html` + P0476R2: `bit_cast<To>(from)` reinterprets the object representation (constexpr-capable, no UB). Introduced as the blessed memcpy for type punning.
- **用例**：`case.cpp`: constexpr `bit_cast<uint32_t>(1.0f)` static_assert == 0x3f800000, double<->uint64 round trip, struct-of-bytes <-> uint32.
- **实测**：three-way identical: cc=0, run_rc=0, md5 a254eecbf9b29057a340ba8d3aee2ce5.
- **判定**：支持。

- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。
