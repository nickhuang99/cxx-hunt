# FTLC 0.5.8 vendored 全编实测：SDL3 3.4.16（2026-12-31）

对象：FTLC 0.5.8 官方 x64-linux（sha256 7a42053ffcecd6fb8678ac6d4de20aae0207e3a4b525f4bb9abcbdeaf09efe13）；SDL3 3.4.16 官方 tar 解到 /tmp/t1204/sdl/SDL3-3.4.16（源码，无预编译库）。对照 gcc 16.2.0。

## 1. 数字
- 源码 tar：github libsdl-org/SDL release-3.4.16（15,640,667 B）。src/ 下 524 个 .c。
- 按 PM 口径排除 wayland/hidapi/dbus/大部分 audio 后剩 **444 个 .c**，ftlc `-std=c17 -O0 -Iinclude -Iinclude/build_config -Isrc`：**417 编译通过 / 27 失败**（93.9% 通过）。6 并发全量 444 个约 2 分钟（含 concurrency）。
- 27 个失败**全部是平台/第三方头缺失**，不是 ftlc 诊断：
  - `windows.h` 10 个（core/windows、dialog/windows、locale/windows、misc/windows、thread/windows×2、tray、main/windows 等）
  - `EGL/eglplatform.h` 3（android）、`emscripten.h` 2、`3ds.h` 1、`psputility.h` 1、`psp2/apputil.h` 2、`kernel.h`(riscos) 1、`screen/screen.h`(qnx) 3、`dev/wscons/*.h`(openbsd) 2、`X11/Xlib.h` 1（x11pen，只这个文件直接 include X11 头）
  - `SDL_DBusContext` 未定义 2（SDL_fcitx.c / SDL_system_theme.c——因排除 dbus 后缺该类型；属裁剪副作用）
- 15 个纯 Linux 核心（SDL.c、SDL_log.c、SDL_error.c、SDL_string.c、SDL_dynapi.c 等）逐个 rc=0，单个 <1 s。

## 2. 能否链接成一个可运行 demo
**能，且用 dynapi 静态链接路径需要绕一个开关**：
- 直接列 `main.c + SDL.c...dynapi.c` 时报 `'SDL_GetAndroidSDKVersion_REAL()' is declared but never defined` 等 —— SDL3 的 dynapi（`SDL_dynamic_API` 默认 1，`SDL_dynapi_procs.h` 把每个公共 API #define 成 `*_REAL`）要求 `SDL_dynapi.c` 里 dlopen 函数替换表；FTLC 的链接器要求所有被引用的声明都有定义，于是把这些 `*_REAL` 全查成「声明未定义」。
- 加 `-DDYNAPI_NEEDS_DLOPEN`（让 `SDL_dynapi.h:76` 设 `SDL_DYNAMIC_API 0`，关掉 dynapi 重命名）后**链接成功**：
  - `ftlc -std=c17 -O0 -DDYNAPI_NEEDS_DLOPEN -I... main3.c SDL_crc16.c SDL_string.c SDL_malloc.c SDL_stdlib.c SDL_getenv.c SDL_memcpy.c SDL_memmove.c SDL_memset.c SDL_iconv.c -o demo3`
  - 0.16 s 编译+链接，产物 3648 B，运行输出 `crc=38712` / `strlen=5`（与 gcc 版一致）。
  - 注意 `SDL_strlcpy` 在 `SDL_string.c:926` 有定义但需要它自己那套宏（`HAVE_STRLCPY` 未设时走内置分支）；demo3 只用了 SDL_crc16/SDL_strlen 就过。
- 首次成功用 `main.c`（调用 SDL_GetVersion）被「定义未找到」拦，是 dynapi 开关 + 需要把 `SDL.c`/`SDL_dynapi.c` 带齐的耦合，不是编译错误。

## 3. 把 SDL3 头+源 vendor 进一个小程序
**可以**：`-I$R/include -I$R/include/build_config -I$R/src` + 把需要的 9 个 `src/stdlib/*.c` 列在命令行即可（上面 demo3 就是）。FTLC 没有 `-l`，必须给源码；给了就编过并链接。**不需要装系统 SDL3**。

## 4. 耗时/内存
- 444 个 .c 全量扫描：6 并发约 2 分钟（平均 ~0.27 s/文件，单文件最大 <3 s）；内存未逐文件量，但 SDL 的 .c 都是小文件（远小于 wesnoth 的 313 MB 峰值）。
- 演示程序 10 个 .c 编译+链接 0.16 s。

## 5. VCMI 的 auto_ptr 墙能否用 -DBOOST_NO_AUTO_PTR=1 绕掉
**能，实测 78 个 auto_ptr 失败里 74 个变 rc=0**：
- 在 VCMI stage C 的同一套 flags（`-std=gnu++20 -O0 -Ilib -I. -Iinclude -I$S/work/include`，$S=01a2c8f1-d8f3-759c-8a80-54e44bcd4284）上加 `-DBOOST_NO_AUTO_PTR=1`，78 个原报 `boost/get_pointer.hpp:48:40 'std::auto_ptr' does not name a type` 的文件逐个重编：**74 通过 / 4 仍失败**。
- 剩下 4 个的首错已不是 auto_ptr（被后续错误挡住）：
  - `lib/battle/CBattleInfoCallback.cpp`、`lib/bonuses/Limiters.cpp` → `BonusSelector.h:50` `FTLC does not support the address of std::function<...>::operator()`（C1 类，VCMI 已知）
  - `lib/rmg/modificators/ObjectDistributor.cpp:50` → `indirection requires a pointer operand`
  - `lib/serializer/SerializerReflection.cpp` → `Limiter.h:166 no matching function for call`（E 类同族）
- 结论：**`-DBOOST_NO_AUTO_PTR=1` 同样适用于 VCMI 的 78 条**（74/78 立即过），Wesnoth 用过的这个 flag 通用；剩 4 条是别的真问题。同时这也说明 VCMI 的「真实通过率」在加 flag 后会从 155/330 提到 **至少 229/330**（155 + 74；剩下 101 个失败中 4 个已确认是其他 bug，其余为 slice 缺头 / FTLC 明确不支持 / boost 探针）。
