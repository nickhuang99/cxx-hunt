# p0136r1-inheriting-constructors-dr — 支持

**判定：支持**

- **规范**：P0136R1 / DR1941 等（New specification for inheriting constructors）；cppreference `language/using_declaration.html` §Inheriting constructors（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/using_declaration.html`）。
- **为什么引入**：C++11 的继承构造器规范实现差异大（成员初始化顺序、默认实参、虚基类），DR1941 并入 P0136R1 统一为「继承构造器只初始化基类子对象，派生成员按默认初始化，虚基类在非最派生对象时跳过调用」。
- **用例**：`case.cpp` 采用 cppreference 例子：`D1`（基类构造后 NSDMI 成员 `y=get()` 求值）、`D2`、DR1941 默认实参 `D3(int v=42)`、`Z : Y, virtual W` 虚基类仅调用一次 `W(0)`。反例 `ext_nondefault_member.cpp`（`D2 f(1.0)`，成员 `B1` 无默认构造）三方均拒绝。
- **实测**（-std=c++17 -O0）：case.cpp 三方 cc=0，run rc=0，输出逐字节相同（md5 4bad351038ef7a306f5334c0e36a18fb，`B1(123) / D1 r=123 y=7 / D2 s=15 z=3 / D3 k=42 / D3 k=5 / W(0) / Z ok`）；`edge/e9_inh_ctor_args.cpp`（多层继承 + 默认实参）三方输出 `11 1 12 1` 相同。反例三方 cc=1 且均给出 no matching constructor 类错误。
- **FTM 注记**：`ftm_probe.cpp` 输出 `__cpp_inheriting_constructors=200802`（ftlc）vs `201511`（gcc/clang）—— 行为已实现但宏值停留在 C++11 值；该差异已由上游 issue #701 覆盖（本批次未新报）。
- **判定：支持**（行为三方一致；FTM 值偏低为已知 #701 类问题，不计行为 DIFF）。
