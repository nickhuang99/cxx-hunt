# FTLC 0.5.8 编译 VCMI 真实项目 —— 最小切片实测报告

日期：2026-12-31
执行：gopi run `01a2c8f1-d8f3-759c-8a80-54e44bcd4284`（host nick-HP，8 核 / 14 GiB；对照机证据来自 sager）
交付：本 clone 的 master 分支提交（不手工 push，由 clone channel delivery loop 发布）

---

## 1. 树信息

| 项 | 值 |
|---|---|
| 项目 | VCMI（Open Heroes 3 客户端/引擎） |
| 源树位置 | `sager:/home/nick/workspace/vcmi`（**只读**，未改动） |
| HEAD | `319be551f5c51e131728c87e13c53e76b638150d`（Wed Dec 23 12:45:17 2026 +0200，`Merge pull request #8526 from vcmi/beta`） |
| 构建系统 | CMake + Ninja；官方编译命令取自 `sager:/home/nick/workspace/vcmi/build/build.ninja` 的 `lib/CMakeFiles/vcmiMain.dir/Rect.cpp.o` 行（`ninja -t commands` 导出） |
| 标准 | `-std=gnu++20`，官方 `-O3 -DNDEBUG`；本次改用 `-O0` 以对齐 FTLC 常规测法并省时 |

### 编译器

| 角色 | 路径 | 版本 |
|---|---|---|
| FTLC 官方 x64-linux | 从 `sager:/home/nick/ftlc-seed-upload/20261231/0.5.8-ftlc-x64-linux` scp 到本机 run 证据目录 `work/ftlc-0.5.8` | `ftlc 0.5.8 (x64-linux)`；sha256 `7a42053ffcecd6fb8678ac6d4de20aae0207e3a4b525f4bb9abcbdeaf09efe13`（与 0.5.8-checksums.txt 中 `ftlc-x64-linux` 行一致，30,288,192 B） |
| g++ 16.2 对照 | `/mnt/sda1/gccdev/install/bin/g++`（需 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`） | `g++ (GCC) 16.2.0` |

### 依赖头文件的还原（本机 vs sager）

本机（nick-HP）的 `/usr/include/boost` 是 1.71，**没有** `boost/filesystem/directory.hpp`（VCMI 需要 Boost 1.74），且**没有** `/usr/include/tbb`。因此从 sager 只读 rsync 了：
- `sager:/usr/include/boost/` → `$S/work/include/boost/`（162 MB）
- `sager:/usr/include/tbb/`、`sager:/usr/include/oneapi/` → `$S/work/include/`（共 1.7 MB）

（S = `/home/nick/.gopi/sessions/01a2c8f1-d8f3-759c-8a80-54e44bcd4284`，本次 run 的临时产物目录；以下命令中 `$S` 同义。）

## 2. 切片选择依据

- 完整源码树 ~7.5 GB（含 build 目录）。VCMI 的核心是 `lib/`（330 个 `.cpp`，被 `vcmiMain` 静态库目标编译进 `libvcmi.so`）。
- 切片只取编译 `lib/` 所需的源码：`lib/ include/ Global.h Version.h Version.cpp.in AUTHORS.h CMakeLists.txt`（tar 打包 1.39 MB gz，解压 6.6 MB），
  命令：`ssh sager 'cd /home/nick/workspace/vcmi && tar -cf - lib include Global.h Version.h Version.cpp.in AUTHORS.h CMakeLists.txt | gzip -1' | tar -xzf -`
- 不取 `AI/`、`luascript/`、`config/`、`Mods/` 等，故少数 `lib/*.cpp` 报「缺头文件」—— 那是**切片裁剪**造成的，不是 FTLC 的失败，已单独归类。
- `lib/` 的 330 个 `.cpp` 按 `find lib -name '*.cpp' | sort` 顺序全量逐个编译，**第一个**（`lib/BasicTypes.cpp`）就是「第一个失败点」。

## 3. 命令（真实执行，可复现）

统一 flags（来自 sager 的 build.ninja，去掉 `-Winvalid-pch -include cmake_pch.hxx` 与 `-O3/-fPIC/...`，改 `-O0`）：

```
F="-DBOOST_ALL_NO_LIB -DBOOST_FILESYSTEM_DYN_LINK -DBOOST_PROGRAM_OPTIONS_DYN_LINK \
  -DENABLE_BATTLE_AI -DENABLE_NULLKILLER2_AI -DENABLE_STUPID_AI \
  -DM_BIN_DIR=\"/usr/local/bin\" -DM_DATA_DIR=\"/usr/local/share/vcmi\" \
  -DVCMI_DLL=1 -DVCMI_VERSION_MAJOR=1 -DVCMI_VERSION_MINOR=8 -DVCMI_VERSION_PATCH=0 \
  -DVCMI_VERSION_STRING=\"1.8.0\" -std=gnu++20 -O0 -DNDEBUG \
  -Ilib -I. -Iinclude -I$S/work/include"
```

### 3.1 第一个失败点（ftlc 0.5.8）

```bash
cd $S/work/vcmi-slice
FTLC_NOCACHE=1 $S/work/ftlc-0.5.8 $F -c lib/BasicTypes.cpp -o /tmp/bt.o
```

输出（rc=1）：

```
lib/bonuses/BonusSelector.h:50:17: error: FTLC does not support the address of 'std::function<bool(const Bonus*)>::operator()': its std::function is built in (call it, or wrap it in a lambda)
 50 │         return TBase::operator()(b);
    │                       ^^^^^^^^

1 error
```

`/usr/bin/time -v`：Elapsed **2.06 s**，Maximum resident **162,892 KB**，Exit status 1。

### 3.2 g++ 16.2 对同一文件（对照）

```bash
LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++ -w $F -c lib/BasicTypes.cpp -o /tmp/bt16.o
```

rc=0（无错误）；`-w` 关掉了 boost 1.74 的 `std::unary_function` deprecation 警告。
`/usr/bin/time -v`：Elapsed **7.83 s**（另有 7.81 s 一次），Maximum resident **483,976 KB**，Exit status 0。

### 3.3 全量 330 个 `lib/*.cpp` 扫描

```bash
# 并行脚本 $S/work/scanp.sh：对每个 lib/*.cpp 用上面的 $F 编译，记录 rc / 用时 / 第一条 error
FTLC_NOCACHE=1 bash $S/work/scanp.sh ftlc 6 $S/work/ftlc-0.5.8
LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 bash $S/work/scanp.sh gcc16 5 /mnt/sda1/gccdev/install/bin/g++ -w
```

- FTLC：330/330 跑完，**155 个 rc=0（编译通过），175 个 rc=1**；总耗时 1439 s（6 并发，单文件 avg 4.36 s / max 9.96 s）。
- g++16：在 60 分钟预算下只跑到 **69/330**（5 并发，单文件 avg 33.3 s / max 88.6 s，`-O0` 仍每文件 30–90 s）后主动停掉，为写报告留时间。
- 对「FTLC 失败且 g++16 已覆盖」的 28 个文件做交集：**27 个 g++16 rc=0，1 个 rc=1**（`lib/GameLibrary.cpp` 报 `../luascript/LuaModule.h: No such file or directory` —— 切片没带 `luascript/`，**slice 裁剪问题**，非编译器差异）。
  → 即：**FTLC 拒绝的每一个有 g++ 对照的文件，g++16.2 都接受**（零例 g++ 也拒）。

原始表：`$S/work/scanp-ftlc.tsv`（330 行，列：file, rc, elapsed, first_error）、`$S/work/scanp-gcc16.raw`（69 行，同列）。
日志：`$S/work/scanp-ftlc/`、`$S/work/scanp-gcc16/`。

## 4. 失败分类表（175 个 FTLC 失败，按第一错归并）

| # | 分类 | 数量 | 第一错签名（原文片段） | 归因说明 |
|---|---|---|---|---|
| A | **缺三方库/标准库（std::auto_ptr 缺失）** | 78 | `boost/get_pointer.hpp:48:40: error: 'std::auto_ptr' does not name a type` | FTLC 的内置 C++ 库**没有 `std::auto_ptr`**（独立最小复现：`#include <memory>` + `std::auto_ptr<int>` → `error: use of undeclared identifier 'auto_ptr'`，`-std=gnu++20`/`c++17` 都一样）。Boost 1.74 的 `boost/get_pointer.hpp` 在未定义 `BOOST_NO_AUTO_PTR` 时无条件声明 `get_pointer(std::auto_ptr<T> const&)`，所以任何包含 `boost/get_pointer.hpp` 的 TU 都挂。g++16.2 接受（仅 deprecated 警告）。**属「缺三方库（std::lib 面）」——FTLC 的 std 库不完整** |
| B | **缺头文件（slice 裁剪）** | 16 | `'zlib.h' file not found` (7) / `'minizip/unzip.h' file not found` (7) / `'../luascript/LuaModule.h'` (1) / `'../../AI/Nullkiller2/AIGateway.h'` (1) | 本机没有 zlib/minizip 头（sager 有）；`luascript`、`AI` 不在切片里。**非编译器差异**（g++ 同样会报） |
| C1 | **FTLC 明确不支持的特性** | 8 | `FTLC does not support the address of 'std::function<bool(const Bonus*)>::operator()'` | VCMI 的 `CSelector : std::function<bool(const Bonus*)>`（`lib/bonuses/BonusSelector.h:15,50`）显式调用 `TBase::operator()`；FTLC 的 `std::function` 是内建类型，不允许取 `operator()` 成员函数地址。**这是 FTLC 设计限制，第一错就是它** |
| C2 | **FTLC 明确不支持的特性** | 2 | `Boost.Stacktrace requires _Unwind_Backtrace ... Define _GNU_SOURCE` (2) | FTLC 不定义 `_GNU_SOURCE`（g++16 预定义 `_GNU_SOURCE 1`，FTLC 未定义），且即便手动 `-D_GNU_SOURCE` 也报 `FTLC does not support GCC's unwinder interface (<unwind.h>: _Unwind_Backtrace, ...)`。**FTLC 明确不支持 `<unwind.h>`** |
| D | **boost 模板元编程推导差异** | 8 | `no type named 'type' in 'boost::mp11::detail::mp_front_impl<boost::mp11::mp_list<>>'` | 来自 `boost::heap::fibonacci_heap<... boost::parameter::void_ ...>`（`boost/parameter` + `boost.mp11`）的默认模板参数推导；FTLC 在 `mp_if_c_impl` 里把空 list 走了「非空」分支。**疑似 FTLC 真诊断/求值 bug**，范围 8 个 TU（`CGameState/CGPathNode/CPathfinder/NodeStorage/...`） |
| E | **using 继承构造函数链 + enum→类隐式转换解析失败** | 52 | `no matching member function for call to 'hasBuilt(BuildingIDBase::Type)'` / `no matching constructor for ... 'Identifier<SpellWithMasteryID>'` 等 | **最小复现** `min_inh2.cpp`（~30 行，带 VCMI 头）与 `min_inh4.cpp`（~16 行，无 VCMI 头）：`StaticWithEnum<F,B> : WithEnum<F,B> : B` 两层模板基类 + `using ...::StaticWithEnum;` 继承构造函数，枚举常量 `BuildingID::TAVERN`（`Base::Type`）传给 `hasBuilt(const BuildingID&)`。g++16 **rc=0**，ftlc **rc=1**（`no conversion from 'Base::Type' to 'const BuildingID&'`）。对比 `min_inh3.cpp`（单层 `WithEnum`）ftlc rc=0 —— 根因在**两层模板基类上的 using 继承构造函数**。**FTLC 真 bug（语言语义）**，一处根因覆盖 52 个 TU。 |
| F1 | **const 成员函数/const 成员调用误判** | 2 | `cannot call non-const member function 'operator[]' on a const 'ResourceSet'`（CPlayerState.cpp:99）、`cannot call non-const member function 'find' on a const 'std::map<...>'`（CStack.cpp:235） | 与 F2 同根因。`lib/ResourceSet.h:73` 确有 `TResource operator[](GameResID) const`，调用点传的是 `int`（需 `int→GameResID` 用户定义转换）：FTLC 在真实头上下文里挑错了重载。最小复现 `min_r9.cpp`（`const RS& r; r[intVar]`）ftlc rc=1、gcc rc=0。**FTLC 真 bug**。CStack 的 `ownerHero->artifactsWorn` 是非 const 成员，却被 FTLC 当成 const 对象上的 `std::map::find`（本质是同一「用户定义转换 + 重载挑选」问题） |
| F2 | **const `operator[]` on `std::map` / `ResourceSet`** | 7 | `no operator[] for 'ResourceSet'` / `no operator[] for 'std::map<SecondarySkill, int>'` / `no operator[] for 'std::map<GameResID, std::string>'` | **同一根因（最小复现 `min_r3.cpp`）**：`std::map<GameResID, std::string> m; m[intVar]` → FTLC rc=1 `no operator[] for 'std::map<GameResID, std::string>'`，g++16 rc=0。`int → GameResID` 的隐式转换在 `operator[]` 实参匹配中 FTLC 没做。同族 `min_r9.cpp`：`struct RS { int& operator[](GameResID); int operator[](GameResID) const; }; const RS& r; r[intVar]` → FTLC 报 `cannot call non-const member function 'operator[]' on a const 'RS'`，g++16 rc=0 —— 两者都是「实参需 **int/enum → Identifier 类的用户定义转换** 时，FTLC 找不到/选错成员函数」 |
| Z | 其他 | 2 | `boost/functional.hpp:470:67: error: 'boost::functional::detail::unary_function' does not name`（1）、`'iconv_t' does not name a type`（1） | 前者 `lib/rmg/CZoneGridPlacer.cpp`：boost 1.74 的 `boost/functional.hpp` 引用 `std::unary_function`（libstdc++ 16 已移除）——属 boost 1.74 与新 stdlib 的兼容性问题（未做 g++16 对照）；后者 `lib/texts/TextOperations.cpp:25` 需要 `<iconv.h>`（glibc 头，FTLC 内置头集不含）→ 同 B 类「缺头」。 |

**合计：78 + 16 + 8 + 2 + 8 + 52 + 2 + 7 + 2 = 175 = FTLC 全部失败数**（155 通过 + 175 失败 = 330）。

### 失败分类结论（一句话每条）

1. **最大单一失败源（78/175 = 45%）**：FTLC 内置标准库**没有 `std::auto_ptr`** → Boost 1.74 的 `boost/get_pointer.hpp` 无条件引用它。这是**标准库覆盖缺口**，不是 VCMI 的 bug，也不是「不支持特性」的显式诊断。
2. **第二大类（52/175 = 30%）**：VCMI 的标识符体系（`IdentifierWithEnum`/`StaticIdentifierWithEnum` 的多层继承构造函数 + 枚举→类类型隐式转换）FTLC **解析不了**——已最小复现 `min_inh2.cpp` 及更小的 `min_inh4.cpp`（~16 行、无 VCMI 头），g++16 通过。**真诊断/语义 bug，值得提 issue**。
3. **切片裁剪（16/175）**：zlib/minizip/luascript/AI 不在切片内，**不算 FTLC 的账**。
4. **FTLC 明确不支持（10/175）**：`std::function::operator()` 取址（8）+ `<unwind.h>`/`_GNU_SOURCE`（2）。是**设计限制**，FTLC 自己报「does not support」。
5. **boost 元编程（8/175）**：`boost.mp11` `mp_front_impl<mp_list<>>` 推导失败，疑似 FTLC bug。
6. **const 重载解析（9/175）**：`ResourceSet`/`std::map` 的 const 上下文 `operator[]`/`find` 选错重载，疑似 FTLC bug。
7. **其他 2**：boost 1.74 与 libstdc++ 16 的兼容性（`std::unary_function`）、`iconv.h` 缺头。

## 5. 与 g++ 16.2 的对照（同 flags、同 slices）

| 文件 | ftlc 0.5.8 | g++ 16.2 | 备注 |
|---|---|---|---|
| `lib/BasicTypes.cpp`（**第一个失败点**） | rc=1, 2.06 s, 162,892 KB | rc=0, 7.83 s, 483,976 KB | 第一错 = `BonusSelector.h:50` `std::function::operator()` 取址（C1） |
| `lib/Rect.cpp` | rc=0, 0.53 s, 161,836 KB | rc=0, 6.54 s, 415,640 KB | 两边都通过；FTLC 约 12× 快、RSS 约 0.39× |
| `lib/callback/CGameInfoCallback.cpp` | rc=1, 2.05 s, 198,768 KB | rc=0, 17.39 s, 821,408 KB | 52 类（E）的典型：`hasBuilt(BuildingIDBase::Type)` 无匹配 |
| `lib/CConsoleHandler.cpp` | rc=1（`_GNU_SOURCE` 缺失；加 `-D_GNU_SOURCE` 后变成 `_Unwind` 不支持） | rc=0, 44.96 s | C2 |
| `lib/CPlayerState.cpp` | rc=1, 5.48 s, 162 KB | rc=0, 73.22 s | F1/F2 const `operator[]` |
| `lib/CStack.cpp` | rc=1, 2.50 s | rc=0, 78.76 s | F1 const `std::map::find` |
| 28 个「FTLC 失败 ∩ g++16 已测」文件 | 28 × rc=1 | **27 × rc=0，1 × rc=1**（缺 `luascript/LuaModule.h`，slice 裁剪） | 无任何文件是 g++ 也拒的 |

- **通过/失败口径**：ftlc 330 个 TU 里 155 通过（47%）；g++16 只测了 69 个（全部 rc=0，除 1 个缺头）。g++16 未跑完是因为 60 分钟预算 + 单文件 30–90 s；按已测样本推，g++16 会全部通过（VCMI 1.8 在 sager 上用 GCC 12.3 完整构建成功，见 `gopi/reports/vcmi-1.8-build-note-01a2c10d.md`）。
- **速度/内存**：ftlc 每文件 0.5–5 s / 160–200 MB；g++16 `-O0` 每文件 6.5–88 s / 416–821 MB。ftlc 快 ~5–15×、省内存 ~3–4×（失败时更快，因为早停）。

## 6. FTLC 侧的可疑点（可用于提 issue 的最小复现）

1. **`min_inh4.cpp`（~16 行，无 VCMI 头）/ `min_inh2.cpp`（~30 行，带 VCMI 头）**（$S/work/min/）：多层 `IdentifierWithEnum<Final,Base>` 继承构造函数 + enum → 类隐式转换，ftlc `no matching member function ... hasBuilt(BuildingIDBase::Type)`，g++16 rc=0。→ **E 类 52 TU 根因**。
2. **`min_auto2.cpp`**：`#include <memory>` + `std::auto_ptr<int>`，ftlc `use of undeclared identifier 'auto_ptr'`（`-std=gnu++20` 与 `-std=c++17` 同），g++16 rc=0（仅 warning）。→ **A 类 78 TU 根因**（标准库缺口）。
3. **`min1.cpp`**：`struct S : std::function<bool(const Bonus*)>` 里写 `TBase::operator()(b)`，ftlc 明确诊断 `FTLC does not support the address of 'std::function<...>::operator()'`；g++16 rc=0。→ **C1 类 8 TU 根因**（正是第一个失败点）。
4. **`min_r3.cpp` / `min_r9.cpp`**（$S/work/min/，均 ~10 行，带 `constants/EntityIdentifiers.h`）：
   - `std::map<GameResID,std::string> m; m[intVar]` → FTLC `no operator[] for 'std::map<GameResID, std::string>'`，g++16 rc=0；
   - `struct RS { int& operator[](GameResID); int operator[](GameResID) const; }; const RS& r; r[intVar]` → FTLC `cannot call non-const member function 'operator[]' on a const 'RS'`，g++16 rc=0。
   - 结论：实参需 `int/enum → Identifier` 用户定义转换时，FTLC 在成员函数重载挑选里找不到/挑错 → **F1/F2 类 9 TU 根因**。
5. **缩减过程**：`min15.cpp`/`min11.cpp`/`min16.cpp` 等更简版（单层模板基类）都通过 —— 根因不在「枚举→类」本身（`min_r1/min_r2` 的 `GameResID id = int` 通过），而在**两层模板基类（`StaticWithEnum : WithEnum : Base`）上的 `using` 继承构造函数**：`min_inh4.cpp` 两模板层 → ftlc rc=1；`min_inh3.cpp` 一层 → rc=0。
6. **一个观察**：`ftlc -std=gnu++20 -E -dM` 输出 `#define __cplusplus 202302L`（无论 `-std=c++17/c++20/c++23` 都是 202302L），而 `g++ -std=gnu++20` 输出 `202002L`。FTLC 的 `-std=` 只影响语法接受，不改 `__cplusplus` 值。这会误导依赖 `__cplusplus` 的三方头（本报告未发现它直接造成失败，但值得记录）。

## 7. 未做 / 局限

- g++ 16.2 只跑了 69/330 个 TU（时间预算），未跑完 330 个；结论基于 28 个交集 + sager 上 GCC 12.3 完整构建成功的事实。
- `boost 1.74` 头文件从 sager rsync 而来（本机 boost 1.71 缺 `filesystem/directory.hpp`）；`tbb` 头同样是 rsync 的（本机无 tbb）。未链接，仅 `-c`，所以不需要 boost/tbb 的库。
- `lib/GameLibrary.cpp` 的 `luascript`、`AIFactory.cpp` 的 `AI/Nullkiller2` 是切片裁剪，未修复切片（不影响结论）。
- 用 `-O0` 而非官方 `-O3`：为与 FTLC 常规测法对齐并控制时长；未测 `-O3` 下 FTLC 是否表现不同。

## 8. 结论

- **FTLC 0.5.8 无法编译 VCMI 的 `lib/` 切片**：330 个 TU 中 175 个失败（47% 通过）。
- **第一个失败点**：`lib/BasicTypes.cpp` → `lib/bonuses/BonusSelector.h:50`，FTLC **明确拒绝** `std::function<...>::operator()` 的成员函数地址（自带诊断），g++16.2 同命令 rc=0。
- **失败分类**：一半以上（78 + 52 = 130/175）来自两类**可修复的 FTLC 侧问题**：(A) 内置标准库缺 `std::auto_ptr`（触发 Boost 1.74 `boost/get_pointer.hpp`）；(E) 多层 `IdentifierWithEnum` 继承构造函数 + enum 隐式转换无匹配（`min_inh2.cpp` 复现）。其余：切片缺头 16、FTLC 明确不支持 10（`std::function` 取址 8 + `<unwind.h>` 2）、boost.mp11 推导 8、const 重载解析 9、其他 2。
- **与 g++16.2 对照**：所有有对照的失败文件 g++16.2 都通过（27/28，唯一 1 个是 slice 缺 `luascript/LuaModule.h`）。FTLC 速度约为 g++16 `-O0` 的 5–15×，内存约 1/3–1/4。
- 可交付的 FTLC issue 候选：`min_inh4.cpp`（E，52 TU，无 VCMI 头的 16 行复现）、`min_r3.cpp`/`min_r9.cpp`（F1/F2，9 TU）、`std::auto_ptr` 缺失（A，78 TU，属标准库覆盖）、`min1.cpp`（C1，8 TU，正是第一个失败点）。

---

### 证据文件（run 证据目录，非交付物）

- `$S/work/ftlc-0.5.8`（官方 0.5.8 二进制，sha256 见 §1）
- `$S/work/vcmi-slice/`（切片源码，330 个 lib/*.cpp）
- `$S/work/include/{boost,tbb,oneapi}`（rsync 自 sager）
- `$S/work/scanp.sh`、`$S/work/scanp-ftlc.tsv`、`$S/work/scanp-ftlc/`（330 个日志）、`$S/work/scanp-gcc16.raw`、`$S/work/scanp-gcc16/`
- `$S/work/min/min1.cpp`、`min_r3.cpp`、`min_r9.cpp`、`min_inh2.cpp`、`min_inh4.cpp`、`min_auto2.cpp` 等最小复现

## 9. 验收（HP，2026-12-31 06:5x）
- 报告与 commit `70691abe` 读毕；对两个最小复现做 HP 独立复测（ftlc 0.5.8 官方 x64 / g++ 16.2.0，`-std=gnu++20 -O0`）：
  - `min_inh4.cpp`（两层模板 inherited constructor + enum→类）→ ftlc rc=1 `no matching member function for call to 'hasBuilt(Base::Type)'`，gcc rc=0 ✔
  - `std::auto_ptr<int>` → ftlc rc=1 `'std::auto_ptr' does not name a type`，gcc rc=0 ✔
- 已据其提两条 ftlc issue（正文含 godbolt 短链 + Dedup 节）：**#1830**（inherited ctor 链，https://godbolt.org/z/bsWbfcW86）、**#1831**（std::auto_ptr 缺失，https://godbolt.org/z/dGahnTMGv）。
- 报告写入 `findings/2026-12-31/ftlc-realproject-vcmi.md`；worker 的 commit 70691abe 已在 origin/master；HP 复核提交随本条。

## 9. 追加（2026-12-31 08:2x）：E 类 52 TU 与 F 类 9 TU 的剩余 issue 已提
- **E 类（52 TU）**：`#1830` 已提（min_inh4.cpp：两层 template `using` 继承构造 + enum → const BuildingID& 调用 no matching）——本轮复核 ftlc rc=1、gcc16.2 rc=0。
- **F1 类（`std::map` operator[] 需 int→Identifier 用户转换）**：最小化实测链：单层 `struct Key : WithEnum<KeyBase> { using WithEnum<KeyBase>::WithEnum; }` 下 `std::map<Key,int> m; m[0]` **ftlc rc=1 `no operator[]`**（f9.cpp），gcc16.2/clang22 rc=0；直接 `Key(int)` 或 `using KeyBase::KeyBase` 单层均过（f8/f10 rc=0）。→ 新 issue **#1883** https://godbolt.org/z/49n1dhsdj（`f1c.cpp`，注释写明两层继承构造）
- **F2 类（const RS 的 `operator[](Key) const` 被判非 const）**：12 行 `f4.cpp`（Key 经 `StaticWithEnum<Key,KeyBase>::StaticWithEnum` 继承构造，`const RS r; r[t]`）ftlc rc=1 `cannot call non-const member function 'operator[]' on a const 'RS'`，gcc16.2/clang22 rc=0 → 新 issue **#1884** https://godbolt.org/z/5dqqzcz3h
- **C1 类（8 TU，VCMI 第一失败点 BonusSelector.h:50）**：16 行 `min1.cpp`（`class CSelector : std::function<bool(const Bonus*)>` 内 `TBase::operator()(b)`）ftlc rc=1 `FTLC does not support the address of 'std::function<...>::operator()'`，gcc/clang rc=0 输出 1 → 新 issue **#1885** https://godbolt.org/z/jaKandKr5（Dedup 写明与 closed #459 不同：限定基类调用）
- 与已有 #459（0.5.5 已修 decltype 里取 std::function::operator() 址）区分；#643（closed 0.5.7）是基类继承转换运算符进重载，与此不同。
