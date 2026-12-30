# FTLC 0.5.8 编译真实项目切片：Battle for Wesnoth（2026-12-31）

> 对象：FTLC 官方二进制 `/mnt/sda2/clangdev/ftlc-0.5.8/official/ftlc-x64-linux`（30,288,192 B，sha256 `7a42053ffcecd6fb8678ac6d4de20aae0207e3a4b525f4bb9abcbdeaf09efe13`，`ftlc 0.5.8 (x64-linux)`）。
> 被测项目：Battle for Wesnoth，zbook 上 `/home/nick/work/wesnoth`（**只读**，未改动；本机 nick-HP 没有该树，通过 `ssh zbook 'tar cz … | tar xz'` 拷到本 run 证据目录 `/home/nick/.gopi/sessions/01a2c8f1-dfb8-76b7-9f25-95f6e9554223/w`，16 MB，623 个 `.cpp` 全在，因此后续全部编译在本机进行）。
> 标注约定：**【实测】**= 本机真跑得到的输出/数字；**【读树/读头】**= 读 wesnoth 源码或系统头文件得出（给 `文件:行号`）；**【推断】**= 由前者推出、未单独验证。
> 全部原始日志在 `/home/nick/.gopi/sessions/01a2c8f1-dfb8-76b7-9f25-95f6e9554223/out*`。

---

## 0. 结论速览

| 阶段 | 命令要点 | ftlc 结果 |
|---|---|---|
| S0 裸单文件 | `ftlc -c src/serialization/base64.cpp`（无 `-I`） | **第一错**：`'serialization/base64.hpp' file not found`（rc=1） |
| S1 加 `-I src` | 同上 + `-I src` | `'boost/version.hpp' file not found`（`src/utils/span.hpp:22`） |
| S2 加 boost 头（符号链接 `/usr/include/boost` 到临时目录 `tp/`） | `-I src -I $S/tp` | 10 个 `src/serialization/*.cpp`：**4 过 / 6 败** |
| S3 加 3 个 `-D` 与 1 个 `-include` 垫片（绕 ftlc 自带 libstdc++ 缺的宏/名字） | `-D_GLIBCXX_RELEASE=11 -DBOOST_NO_AUTO_PTR=1 -D_HAS_AUTO_PTR_ETC=0 -include cxxabi_fix.hpp` | 同样 10 个 serialization：**8 过 / 2 败**（剩 1 缺 SDL3 + 1 个 **ftlc 真诊断 bug**） |
| S4 全树 623 个 `.cpp`，S3 那套参数 | 见 §3 | **135 / 623 过**（21.7%），总 wall 48.8 s，单文件峰值 RSS 313,756 KB |
| 对照 g++ 16.2.0 | `/mnt/sda1/gccdev/install/bin/g++ -std=c++23 -c … -I src`（带 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`） | serialization **9/10 过**（只败 `markup.cpp`：缺 SDL3）；ftlc 过的那 116 个 g++ 全过，wall 581 s vs ftlc 33.2 s（**17.5×**），峰值 RSS 528,924 KB vs 168,320 KB（**3.1×**） |

**一句话**：FTLC 0.5.8 能在 wesnoth 上编译约五分之一的翻译单元（135/623），且比 g++ 16 快 6–17 倍、省 3 倍内存；其余失败绝大部分是**环境缺头**（SDL3 427 个、mysql/mariadb 22 个、openssl/pango/fontconfig/vorbis/windows 14 个 = 463 个），真正落在编译器自身的是 **5 个源文件**（3 个语义/查找 bug + 2 个 using-std::views 相关）与 **boost 1.71 模板探针 20 个**（is_incrementable 9、bimap mpl_::na 8、format allocate 1、variant operator() 1、test 1）。**没有遇到 ICE（退出码 4）**。

---

## 1. 树信息【实测】

```
$ ssh zbook 'cd /home/nick/work/wesnoth && git log --oneline -1 && git status --porcelain | wc -l && ls src/*.cpp | wc -l && find src -name "*.cpp" | wc -l'
480ebce0be1 TDG spellcasting.lua: fix whitespace
0
116
623
```

- zbook：Wesnoth 1.19.27+dev（`src/wesconfig.h`），`src/` 623 个 `.cpp`、715 个 `.hpp`，工作树干净；`src/*.cpp` 116 个，`src/serialization/` 10 个，`src/utils/` 9 个，另有 `tests/`(27)、`scripting/`(29)、`actions/`(15)、`units/`(15) 等 30 余个子目录。
- 用户提到 `serialization/utils/config/lexical_cast/unicode`：`config.cpp` 在 `src/` 根；**`lexical_cast` 只有 `src/lexical_cast.hpp`（无 .cpp）**；unicode 是 `src/serialization/unicode.cpp`。
- 两台机器的环境都**没有 SDL3**（zbook：`ls /usr/include/SDL3` 不存在，无 vorbis、无 mariadb；HP：只有 `/usr/include/SDL2`，boost 1.71）。Wesnoth 1.19 需要 SDL3（`src/color.hpp:17` `#include <SDL3/SDL_pixels.h>`）。zbook 有 `/usr/include/openssl/evp.h`，本机 HP 没有装 openssl 头（ftlc 在 HP 上实测缺 openssl/conf.h、openssl/evp.h）。
- boost：HP 为 `/usr/include/boost` **1.71**（`BOOST_VERSION 107100`）；zbook 为 1.74。因为 ftlc 自带系统头镜像、不搜 `/usr/include`，boost 头用**符号链接** `tp/boost -> /usr/include/boost` 加 `-I $S/tp` 让 ftlc 找到。
- 编译参数取自 CMake：`find_package(Boost 1.70 …)`，`BOOST_REQ_COMPONENTS iostreams program_options regex thread random coroutine locale filesystem graph …`（`CMakeLists.txt:59-63`）。

---

## 2. 第一个真实 error 原文【实测】

**S0（裸单文件，无任何 -I）**：

```
$ /mnt/sda2/clangdev/ftlc-0.5.8/official/ftlc-x64-linux -c src/serialization/base64.cpp -o /dev/null
src/serialization/base64.cpp:16:2: error: 'serialization/base64.hpp' file not found
 16 │ #include "serialization/base64.hpp"
    │  ^^^^^^^

1 error
（rc=1）
```

**S1（加 `-I src`）**：

```
$ ftlc -c src/serialization/base64.cpp -I src -o /dev/null
src/utils/span.hpp:22:2: error: 'boost/version.hpp' file not found
 22 │ #include <boost/version.hpp>
    │  ^^^^^^^

1 error
（rc=1）
```

**S1b（试 `-I /usr/include` 让 ftlc 用系统头——反而炸在 glibc 头里）**：

```
$ ftlc -c src/serialization/base64.cpp -I /usr/include -o /dev/null
/usr/include/string.h:28:1: error: '__BEGIN_DECLS' does not name a type
 28 │ __BEGIN_DECLS
    │ ^^^^^^^^^^^^^
    note: 2 follow-on errors suppressed
/usr/include/string.h:47:67: error: expected ';'
 47 │ extern void *memmove (void *__dest, const void *__src, size_t __n)
    │                                                                   ^ add ';' here
（rc=1；同样源文件 `g++ -I /usr/include -c m.cpp` rc=0）
```

同类还有 `__builtin_memchr(const void*, …)` 的 C++ 重载在 ftlc 下报 `invalid conversion from 'const void*' to 'void*'`（g++ 16 rc=0）。**结论：不要给 ftlc 塞 `-I /usr/include`**，它自带的头镜像与宿主 glibc 头不兼容；boost 这类"镜像里没有的三方头"用单独目录 `-I` 即可（路径只含 boost 时 `string.h` 不被触发）。

---

## 3. 尝试的切片与命令、以及第一错之后逐层加参数

### 3.1 `src/serialization/` 10 个 `.cpp` 四连测【实测】

命令模板：`ftlc $D -c <file> -I src -I $S/tp -o $S/out*/u.o`；`$S=/home/nick/.gopi/sessions/01a2c8f1-dfb8-76b7-9f25-95f6e9554223`。

| 文件 | ftlc 裸（`-I src -I tp`） | ftlc `+ -D_GLIBCXX_RELEASE=11 -DBOOST_NO_AUTO_PTR=1` | ftlc `+ -D_HAS_AUTO_PTR_ETC=0 -include cxxabi_fix.hpp` | g++ 16.2 | g++ 11.4 (zbook) |
|---|---|---|---|---|---|
| base64.cpp | ✅ 0.02s / 24MB | ✅ | ✅ | ✅ | ✅ |
| binary_or_text.cpp | ❌ `std::auto_ptr does not name a type`（boost `shared_count.hpp:356`） | ✅ 0.51s | ✅ | ✅ | ✅ |
| markup.cpp | ❌ `'SDL3/SDL_pixels.h' file not found`（`src/color.hpp:17`） | ❌ 同 | ❌ 同 | ❌ 同 | ❌ 同 |
| parser.cpp | ❌ `#error No charconv implementation found.`（`src/utils/charconv.hpp:38`） | ✅ 0.73s | ✅ | ✅ | ✅ |
| preprocessor.cpp | ❌ `no match for 'operator==' ('token_desc::token_type' and 'char')`（738 行） | ❌ 同 | ❌ 同（**ftlc 真 bug**，见 §5） | ✅ | ✅ |
| schema_validator.cpp | ❌ `'std::unary_function' does not name a type`（boost `container_hash/hash.hpp:130`） | ❌ 同 | ✅ 2.60s / 313MB | ✅ | ✅ |
| string_utils.cpp | ❌ `#error No charconv implementation found.` | ✅ 0.43s | ✅ | ✅ | — |
| tokenizer.cpp | ✅ 0.02s | ✅ | ✅ | ✅ | — |
| unicode.cpp | ✅ 0.08s | ✅ | ✅ | ✅ | ✅ |
| validator.cpp | ✅ 0.01s | ✅ | ✅ | ✅ | ✅ |

**合计**：裸 4/10 → +2 个 `-D` 7/10 → +`-D_HAS_AUTO_PTR_ETC=0` 8/10；g++16 9/10（只缺 SDL3）。`src/config.cpp` 在 `-I src -I tp` 下 ftlc 就过（0.80–0.94 s / 137 MB；g++16 17.8–20.0 s / 398 MB）。

三个 `-D`/`-include` 各自对应的 ftlc 缺失（全部实测，最小复现见 §5）：
1. **`_GLIBCXX_RELEASE` / `__GLIBCXX__` 未定义**：`#if defined(_GLIBCXX_RELEASE) && _GLIBCXX_RELEASE >= 11` 假 → `charconv.hpp:38` `#error`。`-D_GLIBCXX_RELEASE=11` 绕过（`__cplusplus=202302`，`__cpp_lib_to_chars=201611` 存在，语义上合理）。实测 ftlc 默认 `_GLIBCXX_RELEASE=undefined, __GLIBCXX__=undefined`；g++11 为 11，g++16 为 16。
2. **ftlc 自带 libstdc++ 无 `std::auto_ptr`**：boost 1.71 的 `shared_count.hpp:356` 受 `BOOST_NO_AUTO_PTR` 守卫，`-DBOOST_NO_AUTO_PTR=1` 绕过。实测 g++16 有 `std::auto_ptr`（仅 deprecated 警告），ftlc 报 `use of undeclared identifier 'auto_ptr'`。
3. **ftlc 自带 libstdc++ 无 `std::unary_function`**：boost 1.71 `container_hash/hash.hpp:130` 在 `#if defined(_HAS_AUTO_PTR_ETC) && !_HAS_AUTO_PTR_ETC` 分支之外继承 `std::unary_function`。ftlc 下 `_HAS_AUTO_PTR_ETC` 未定义，`-D_HAS_AUTO_PTR_ETC=0` 让 boost 走自己的 typedef 分支，26 个文件由败转过。g++16/11 都有 `std::unary_function`。
4. **`__cxxabiv1` 命名空间不可见**：`src/utils/general.cpp:26` 用 `__cxxabiv1::__cxa_current_exception_type()`，ftlc 报 `use of undeclared identifier '__cxxabiv1'` 而 `abi::__cxa_demangle` 可用（cxxabi.h 里 `namespace abi = __cxxabiv1;`，读头 `/usr/include/c++/11/cxxabi.h:687`）。ftlc 的头镜像或语义丢了 `__cxxabiv1` 这个名字。垫片 `$S/shim/cxxabi_fix.hpp`（`#include <cxxabi.h>` + `namespace __cxxabiv1 = abi;`）+ `-include` 修好，general.cpp 过。

### 3.2 全树 623 个 `.cpp` 三轮【实测】

| 轮 | 参数 | OK | 总 wall | 峰值 RSS |
|---|---|---|---|---|
| plain（out7） | 仅 `-I src -I tp` | **87 / 623** | 23.5 s（成功者之和） | — |
| stage B（out6） | `-D_GLIBCXX_RELEASE=11 -DBOOST_NO_AUTO_PTR=1 -include cxxabi_fix.hpp` | **116 / 623** | 33.2 s（成功者之和） | 168,320 KB |
| stage C（out9） | stage B + `-D_HAS_AUTO_PTR_ETC=0` | **135 / 623** | 48.8 s（成功者之和） | 313,756 KB |

stage C 的 135 个按目录（`out9/t.tsv` 汇总）：`src/` 根 32、tests 21、ai 14、serialization 11、server 10、scripting 10、utils 8、formula 5、gui 4、addon 4、desktop 3、units 2、terrain 2、generators 2、game_events 2、xBRZ/storyscreen/pathfind/map/font 各 1。
成功单个文件耗时：min 0.01 s，中位 0.32 s，max 0.77 s（stage B 116 个的分布）；stage C 单文件最大 2.60 s（`schema_validator.cpp`，313 MB）。全树没有一次退出码 4。

---

## 4. 失败分类表（stage C，623 个 `.cpp`，首错归类）【实测】

| 类别 | 数量 | 典型首错原文 | 归因 |
|---|---:|---|---|
| ✅ 编过 | 135 | — | — |
| 缺头：SDL3 | 427 | `src/color.hpp:17:2: error: 'SDL3/SDL_pixels.h' file not found`（`SDL_events.h` 39、`SDL_rect.h` 49） | **环境缺三方库**（本机/zbook 均未装 SDL3） |
| 缺头：mariadb++ | 14 | `error: 'mariadb++/connection.hpp' file not found` | **环境/构建参数**（`src/modules/mariadbpp` 子模块需自带 `-I`） |
| 缺头：mysql.h | 8 | `error: 'mysql.h' file not found` | 环境缺三方库 |
| 缺头：其他三方 | 14 | `openssl/conf.h`(8)、`windows.h`(2)、`pango/pango-layout.h`、`fontconfig/fontconfig.h`、`openssl/evp.h`、`vorbis/vorbisfile.h` | 环境缺三方库（windows.h 是 wesnoth 的 `log_windows.cpp`） |
| boost：`is_incrementable` 探针 | 9 | `boost/detail/is_incrementable.hpp:78:7: error: no 'operator++' for 'std::shared_ptr<attack_type>'` | **boost 1.71 + ftlc 语义**（SFINAE 探针误报；g++16 过） |
| boost：bimap `mpl_::na` | 8 | `boost/bimap/detail/manage_additional_parameters.hpp:141:45: error: no type named 'value_type' in 'mpl_::na'` | **boost 1.71 + ftlc 诊断/替换失败**（g++16 过） |
| boost：format `allocate` 2 参 | 1 | `boost/format/alt_sstream_impl.hpp:261:37: error: no overload of 'std::allocator<char>::allocate' takes 2 arguments` | **boost 1.71 假设 C++17 之前 2 参 allocate**（`_RWSTD_NO_CLASS_PARTIAL_SPEC` 分支）；g++16 同样报 `no matching function`（见 §5 对照）——不是 ftlc 独有 |
| boost：variant `operator()` | 1 | `boost/variant/variant.hpp:1028:24: error: no matching member function for call to 'operator()(const spirit_po::default_plural_forms::ternary_op)'`（gettext.cpp） | **ftlc 诊断/重载解析**（g++16 过） |
| boost：test 头 | 1 | `src/tests/main.cpp:22:2: error: #error Compiler misconfiguration - must define BOOST_TEST_DYN_LINK`（`#ifndef BOOST_TEST_DYN_LINK`） | **构建参数缺 `-DBOOST_TEST_DYN_LINK`**（g++ 同样需要；`src/tests/main.cpp:21`） |
| **ftlc 真 bug**：`using std::views::*` 进 namespace | 2 | `src/game_data.cpp:165:51: error: use of undeclared identifier 'reverse'`（`utils::views::reverse`）；`src/formula/variant_value.cpp:255:17: … 'transform'` | **ftlc 语义/查找缺陷**，最小复现 §5.1 |
| **ftlc 真 bug**：friend `operator==` | 1 | `src/serialization/preprocessor.cpp:738:13: error: no match for 'operator==' (operand types are 'token_desc::token_type' and 'char')` | **ftlc 查找缺陷**，最小复现 §5.2 |
| **ftlc 真 bug**：`&std::operator<<` | 1 | `src/server/wesnothd/ban.cpp:648:66: error: use of undeclared identifier 'operator'` | **ftlc 名称查找**，最小复现 §5.3；g++16 过 |
| **ftlc 真 bug**：lower_bound comparator | 1 | `src/server/wesnothd/metrics.cpp:83:105: error: no matching member function for call to 'operator()(const metrics::sample, const simple_wml::string_span)'`） | **ftlc 重载/转换诊断**，g++16 过 |
| 其他 | 1 | `src/key.cpp`：`src/key.hpp:19:2: error: 'SDL3/SDL_events.h' file not found` | 归缺 SDL3 |
| **合计** | 623 | | |

注：把 `src/key.cpp` 并回缺 SDL3 后：缺头 SDL3 427 / OK 135 / 缺头其他 36 / boost 20 / ftlc bug 5。

---

## 5. FTLC 自身缺陷的最小复现（全部【实测】，g++ 16 对照通过）

### 5.1 `using std::views::reverse`（或 `filter`/`transform`/`keys`）放进自己的 namespace 后不可见

```cpp
// $S/out/v7.cpp
#include <ranges>
#include <vector>
namespace V { using std::views::filter; }
int main(){ std::vector<int> v{1,2,3}; int n=0;
  for(int x : v | V::filter([](int x){return x>1;})) n+=x; return n; }
```
`ftlc v7.cpp` → `error: use of undeclared identifier 'filter'`（rc=1）；`g++16 -std=c++23` rc=0。`reverse`/`transform`/`keys` 同样复现（v8/v9）。**对照**：`using std::plus` 进 namespace 正常（uv2.cpp rc=0）；`namespace V { namespace views = std::views; }` 正常（w7.cpp rc=0）；**全局作用域** `using std::views::reverse;` 正常（uv3.cpp 编过且运行输出 `321`）；`namespace V { using N2::reverse; }` 对普通命名空间变量正常（np.cpp rc=0），但基类有 `operator()` 时换报 `no member function named 'operator()'`（nq.cpp）。wesnoth `src/utils/ranges.hpp:37-54` 正是 `namespace utils::views { using std::views::reverse; … }` → `game_data.cpp`、`formula/variant_value.cpp` 两处踩中。【推断】ftlc 对"经 using 声明导入的、类型为带基类闭包对象的命名空间变量"查找/`operator()` 查找有缺陷。

### 5.2 类内 friend 声明的 `operator==` 对嵌套 enum class 找不到

```cpp
// $S/out/r1.cpp（wesnoth preprocessor.cpp 的结构：token_type 是 class 内嵌套 enum class）
struct preprocessor_data {
    struct token_desc { enum class token_type { start, string }; };
    friend bool operator==(preprocessor_data::token_desc::token_type, char);
    friend bool operator==(char, preprocessor_data::token_desc::token_type);
};
bool operator==(preprocessor_data::token_desc::token_type, char) { throw 1; }
bool operator==(char lhs, preprocessor_data::token_desc::token_type rhs) { return rhs == lhs; }
int main(){ return preprocessor_data::token_desc::token_type::start == 'x'; }
```
`ftlc r1.cpp` → `error: no match for 'operator==' (operand types are 'token_desc::token_type' and 'char')`（2 errors，rc=1）；`g++16 -std=c++23` rc=0（运行会 terminate，因为故意 throw）。去掉 friend 的 r2.cpp ftlc rc=0。真实对应：`src/serialization/preprocessor.cpp:725-749`。

### 5.3 `&std::operator<<` 取标准库成员函数地址

`src/server/wesnothd/ban.cpp:648` `std::ostream& (*fn)(std::ostream&, const std::string&) = &std::operator<<;` → ftlc `error: use of undeclared identifier 'operator'`（`did you mean 'operator|'?`），g++16 rc=0。

### 5.4 ftlc 宏/头镜像缺失（已被 §3.1 的 3 个 `-D` + 1 个 `-include` 绕过）

实测（`$S/out/mm.cpp`）：

| 检查项 | ftlc 0.5.8 | g++ 16.2 | g++ 11.4 |
|---|---|---|---|
| `_GLIBCXX_RELEASE` | **未定义** | 16 | 11 |
| `__GLIBCXX__` | **未定义** | 20260807 | 20230528 |
| `std::auto_ptr` | **未声明** | 有（deprecated 警告） | 有 |
| `std::unary_function` | **未声明** | 有 | 有 |
| `__cxxabiv1::` 名字 | **不可见**（`abi::` 可用） | 可见 | 可见 |
| `-std=c++11/14/17/20/23` | 都是 `__cplusplus=202302`；只有 `-std=c++26` → 202400 | — | g++11 `c++23` 是 202100 |
| `#ifdef __has_include` | 报 `use of undeclared identifier '__has_include'` | 正常 | 正常 |
| `#if __has_include(<boost/charconv.hpp>)` | 正常（0） | 正常（0） | 正常（0） |
| `__cpp_lib_ranges` / `__cpp_lib_ranges_stride` | 202302 / 有 | 202302 / 有 | — |
| `-I /usr/include` 下 `string.h` | **报 `__BEGIN_DECLS does not name a type`**（ftlc 镜像 glibc 头时 `__BEGIN_DECLS` 未定义） | 正常 | — |
| `__builtin_memchr(const void*,…)` | 报 `invalid conversion from 'const void*' to 'void*'` | 正常 | — |
| `#include <cxxabi.h>` 的 `-E` 输出 | 头内容不展开到文本流（输出只留 `#include <cxxabi.h>`） | — | — |

**结论：ftlc 使用自己内嵌的 libstdc++/glibc 头镜像**，版本签名（`_GLIBCXX_RELEASE`/`__GLIBCXX__`）与宿主 11/12/16 不同，且缺几个 C++17 前遗留名字（`auto_ptr`、`unary_function`）；`#ifdef __has_include` 与 `#if __has_include()` 行为不一致。

---

## 6. g++ 对照与性能数字（【实测】）

**参照**：`/mnt/sda1/gccdev/install/bin/g++`（GCC 16.2.0，`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`，`g++ -std=c++23 -c <f> -I src`，**不带** boost `-I`，用宿主的 `/usr/include/boost` 1.71）；以及 zbook 自带的 `g++ 11.4.0`（`-std=c++23 -I src`，boost 1.74）。

| 集合 | n | ftlc 结果 | g++16 结果 | ftlc 总 wall / 峰值 RSS | g++16 总 wall / 峰值 RSS | 加速比 |
|---|---:|---|---|---|---|---|
| `serialization/` 10 个 | 10 | 裸 4 / 参数后 8 | 9（`markup.cpp` 缺 SDL3） | 8 个成功者 ≈ 4.6 s（含 schema_validator 2.60 s） | ≈ 100 s（schema_validator 36.99 s 最大） | — |
| `config.cpp` | 1 | ✅ 0.80–0.94 s / 137 MB | ✅ 17.8–20.0 s / 399 MB | — | — | ~20× |
| 36 个文件（stage C 前 ftlc 116 中的子集，逐一成对计时） | 36 | 36/36 ✅ | 36/36 ✅ | **26.6 s** / 164,596 KB max | **167.9 s** / 492,896 KB max | **6.31×** |
| ftlc 的 116 个 OK 全集 | 116 | 116/116 ✅ | **116/116 ✅** | **33.2 s** / 168,320 KB max | **581 s** / 528,924 KB max | **17.52×** |
| stage C 全树 | 623 | 135/623 ✅ | —（只测了 116 的并集 + serialization 10 + config + general + metrics/ban/variant_value → 全部 rc=0，`markup` 因 SDL3 缺头失败） | 48.8 s（135 成功者之和） / 313,756 KB max | — | — |

- 单文件最快/中位/最慢（ftlc stage B 116 个）：0.01 s / 0.32 s / 0.77 s；g++16 最慢 `schema_validator.cpp` 36.99 s / 738,668 KB。**ftlc 峰值 RSS 比 g++16 低 3.1×（168 MB vs 529 MB），wall 低 17.5×**（ftlc 内存 22–42 MB 的旧结论在大型模板 wesnoth 文件上不成立：最大 313 MB）。
- zbook 原生 g++ 11.4 对照（`-std=c++23`）：`serialization/` 10 个 9/10（只 `markup` 缺 SDL3）、`config.cpp` ✅ 3.56 s / 315,992 KB、`general.cpp` ✅ 0.61 s / 97,616 KB —— 与 g++16 相容。

---

## 7. 结论与建议

1. **FTLC 0.5.8 能用 wesnoth 真实代码，但只能覆盖约 1/5 的翻译单元（135/623）**；其中 463 个失败是环境/构建配置缺头（SDL3 427、mariadb++ 14、mysql 8、其他 14），**不是编译器问题**。要更准确的"编译器可达率"，需在带 SDL3+boost1.81+openssl+pango 的完整依赖环境上复测。
2. **FTLC 自身 5 个真缺陷（3 类最小复现已给出，可直接上报）**：
   - `using std::views::filter/reverse/transform/keys` 进自定义 namespace 后不可见（`src/utils/ranges.hpp` 触发，2 个文件）；**wesnoth 里任何用 `utils::views::` 的文件都踩**。
   - 类内 friend 的 `operator==`/`!=` 对嵌套 enum class 找不到（`preprocessor.cpp`，1 个）。
   - `&std::operator<<` 不可见（`ban.cpp`，1 个）。
   - `std::lower_bound` 比较器（`metrics.cpp`，1 个）。
   - 内嵌 libstdc++ 头镜像：无 `_GLIBCXX_RELEASE`/`__GLIBCXX__`、无 `std::auto_ptr`/`std::unary_function`、无 `__cxxabiv1` 名、`-I /usr/include` 下 glibc `string.h` 崩、`__builtin_memchr(const void*)` 误报、`#ifdef __has_include` 报错。**这些不是单文件 bug，是 ftlc 的 "系统头镜像 vs 宿主" 版本错位**（宿主 boost 1.71/1.74 期望 libstdc++ 的旧名字，ftlc 镜像里没有）。
   - 20 个 boost 1.71+ftlc 组合失败（`is_incrementable` 9、`bimap mpl_::na` 8、`variant operator()` 1、`format allocate` 1（g++16 也报，属 boost1.71 老代码）、`boost test` 1（构建参数））——【推断】多为 ftlc 的 SFINAE/模板诊断，g++16 全过。
3. **性能**：在通过编译的 116 个文件上 ftlc 比 g++16 **快 17.5×、RSS 省 3.1×**（33.2 s vs 581 s；168 MB vs 529 MB）。33 s 编完这 116 个文件（~2.5 万行级 TU 均 0.3 s）。但注意 ftlc 的 `-c` 不产出真正机器码（对象是 `.ftlc.tu` 容器，见 `findings/2026-12-31/ftlc-architecture.md`），所以这不是"链接级"时间对比。
4. **给用户的建议**：
   - 对 ftlc，**先修 `using std::views::*` 进 namespace（1 行最小复现）和 friend `operator==`**，这两个是标准 C++ 语义 bug，影响范围最广。
   - **给 ftlc 打"移植补丁"清单**（本次实测有效的 4 条）：`-D_GLIBCXX_RELEASE=11 -DBOOST_NO_AUTO_PTR=1 -D_HAS_AUTO_PTR_ETC=0 -include cxxabi_fix.hpp`（`namespace __cxxabiv1 = abi;`），把 116 → 135；或等待 ftlc 在镜像里补 `_GLIBCXX_RELEASE`/旧名。
   - **补依赖**：装 SDL3 头（427 文件）、boost ≥1.81 或配一个 `-I`、openssl、pango、fontconfig、vorbis、`src/modules/*` 的 `-I`。装完后重跑 `run_stageC.sh` 形式的全树扫描即可得到真正"编译器可达"的剩余数。
   - 不要把 `-I /usr/include` 给 ftlc（会炸在 glibc `string.h`），boost 三方圆头用单独目录 symlink。
5. **与既有 FTLC 研究的关系**：`findings/2026-12-31/ftlc-architecture.md` 已有"`-c` 产出 `.ftlc.tu` 容器"的结论；本报告在此基础上补了**真实大项目**的第一手可达率与失败分布，可作为"FTLC 对真实 C++ 项目就绪度"的一个基线。

---

## 8. 可重跑脚本（本 run 证据目录，非交付物）

`$S = /home/nick/.gopi/sessions/01a2c8f1-dfb8-76b7-9f25-95f6e9554223`

- `$S/run_rest.sh`（stage B 全树）、`$S/run_plain_all.sh`（裸全树）、`$S/run_gxx116.sh`（g++16 对 116 个计时）、`$S/run_stageC.sh`（stage C 全树 135）。
- 结果表：`$S/out7/t.tsv`（87）、`$S/out6/t.tsv`（116）、`$S/out9/t.tsv`（135）、`$S/out8/t.tsv`（g++16 116 个）、`$S/out4/ser_ftlc.tsv`、`$S/outg2/gxx36.tsv`、`$S/out4/ftlc36.tsv`。
- 最小复现：`$S/out/v7.cpp v8.cpp v9.cpp uv.cpp uv3.cpp np.cpp nq.cpp r1.cpp r2.cpp ac.cpp uf.cpp dep.cpp ft.cpp mm.cpp`。
- 垫片：`$S/shim/cxxabi_fix.hpp`、`$S/tp/boost -> /usr/include/boost`。
- 树副本：`$S/w`（wesnoth `src/` 只读拷贝）。

## 9. 验收（HP，2026-12-31 07:2x）
- 报告 23,614B（worker commit `2b13dc40`）读毕；HP 独立复测报告 §5 两条最小复现（ftlc 0.5.8 官方 x64 / g++ 16.2.0 / clang 22.1.8，`-std=c++23 -O0`）：
  - `v7.cpp`（`namespace V { using std::views::filter; }` → `V::filter`）→ ftlc rc=1 `use of undeclared identifier 'filter'`；gcc/clang rc=0 ✔
  - `r1.cpp`（类内 friend operator== 对嵌套 enum class）→ ftlc rc=1 `no match for 'operator=='`；gcc/clang rc=0 ✔
- 已据其提两条 ftlc issue（正文含 godbolt 短链 + Dedup 节 + comment）：**#1843**（https://godbolt.org/z/5TPq3hxaE）、**#1844**（https://godbolt.org/z/4qd3Gq3oG）。
- 关键数字接受：623 个 src/*.cpp → stage C 135 过（21.7%）；缺头 463（SDL3 427）、boost 探针 20、ftlc 真 bug 5；g++16 对照 116 个全过，ftlc 快 17.5×、RSS 低 3.1×。

## 10. 追加：Wesnoth 第 5 条真 bug（lower_bound 比较器）最小化并提 issue #1854（HP 07:4x）
- 报告 §5 的 `src/server/wesnothd/metrics.cpp:83` 错误复现为 12 行 `cv2.cpp`：`std::vector<sample> v(2); std::lower_bound(v.begin(), v.end(), n, cmp())`，`sample` 有 **非 const** 转换函数 `operator const span&()`；ftlc rc=1 `no matching member function for call to 'operator()(const sample, const span)'`，g++16.2 与 clang22.1.8 均 rc=0。
- 根因实测：ftlc 把元素当 `const sample` 传给 comparator（`operator()` 参数 `(const sample, const span)`），而 vector<T>::iterator 解引用是 `T&`（非 const），非 const 转换函数可用。对照 `const sample cs; const span& b=cs;` 三家都正确拒绝（cv1/cv3.cpp）。
- 已提 **#1854** https://godbolt.org/z/Wqafj1c8q（正文含 godbolt 短链+Dedup，comment 8237442833）。
- 至此 Wesnoth 报告的 4 条真 bug（views 用 using、friend operator==、&std::operator<<、lower_bound 比较器）全部提为 issue：#1843、#1844、#1848、#1854。
