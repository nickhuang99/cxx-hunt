## 6. 自写 plugin（provider）+ dlopen/targets + 第二个工具（05:20–05:40 CST，按 PM 05:20 令）

### 6.1 自写 plugin `ini`（写一个真插件，不是跑 example）
目录 `work/plugin-own/`（源码 `ini.cpp`，README.md 有全部命令/输出）。约 230 行 C++，`FTLC_PLUGIN({.name="ini", .providers={".ini"}, .provide=...})`，插进源码树 `plugins/ini/ini.cpp` + `plugins/ftlc_plugins.inc` 一行，`FTLC=./ftlc sh plugins/build.sh` 重建成功（rc=0），`./ftlc-plugins --plugins` 多出 `ini  provider .ini`（8→9 个）。
`__import("app.ini")` 把 INI 在**编译期**变成带类型的 constexpr 常量（bool / long / 十六进制 / double / 引号字符串 / 裸字符串；`[section]` → `namespace ini_<section>`；数组 → `long ports[]` / `std::string_view tags[]`），编译器照常做类型检查：
```
$ ./ftlc-plugins -O2 -o app app.cpp && ./app
logscan top=2 rate=0.25 verbose=1 level=ERROR
max_bytes=4096 ports=3:80,443,8080 tags=2:b
```
4 条错误诊断全部落在 .ini 的行列，并带 `note: in expansion of provider from plugin ini` + 指向 `__import` 的那一行：
`bad.ini:2:1: error: duplicate key 'name' in section 'global'`；`bad3.ini:2:1: error: array 'ports' has mixed element types`；`bad4.ini:1:2: error: section name '' is not an identifier`；`bad2.ini:2:13: error: invalid number '12abc'`；以及用户侧类型不符 `app2.cpp:4:67: error: cannot convert 'const std::string_view' to 'long'`。
踩坑：① 把 `namespace ini_` + name + ` {` 拆成 3 个 `out.code()` 会让插件拼出坏代码（`expected '{' but found 'identifier'`）——一个 piece 必须完整闭合；② 数组混类型与 `12abc` 要插件自己检，不然会静默变成 `std::string_view`。

### 6.2 `docs/shared-libraries.md`（dlopen, experimental）与 `docs/targets.md`
见 `work/dlopen/README.md`。要点：
| 命令 | 实测输出 |
|---|---|
| `ftlc -O2 -o dl_nodl dl.cpp && ./dl_nodl` | `dlopen failed: FTLC loads shared libraries only in a program built with -fdlopen` rc=1（静态 ELF） |
| `ftlc -fdlopen -O2 -o dl_dl dl.cpp && ./dl_dl` | `dlopen libm.so.6 ok at 0x176f02d0` / `cos(0.0) = 1.000` rc=0（动态 ELF，ldd 见 libc.so.6 + libdl.so.2） |
| `./dl_dl libnothere.so` | `dlopen failed: libnothere.so: cannot open shared object file: No such file or directory` rc=1 |
| `ftlc -fdlopen -pie -o dl_pie dl.cpp` | 警告 `-pie has no effect with -fdlopen: the program loads at a fixed address`（与文档一致） |
| `ftlc -march=x86-64 / -march=native / -pie` | 均 rc=0 跑出 `ok`；`-pie` 产物 `ELF … static-pie linked`；`-S` 输出头 `# arch.cpp: FTLC 0.5.10 -O3, …（decoded by objdump）` |
多 target：文档写明每个 target 是独立二进制、没有 `-target`；本机只有 x64-linux（+ ftl-ts），a64-linux/a64-macos/x64-windows/wasm 各自独立二进制**未下载未测**（如实记录，不外推）。

### 6.3 第二个 Agent 小工具 `todo`（TODO/FIXME/HACK/XXX → TSV）
`work/todo-tool/todo.cpp`（`--counts`、`-h`、未知选项=2、缺文件=1；识别 // 与 /* 注释里的 4 种 tag）。
```
$ /usr/bin/time ftlc -O3 -o todo todo.cpp   → 0.06 s; 37184 B static ELF
$ /usr/bin/time g++  -O3 -o todo_gcc ...    → 0.84 s; 22648 B dynamic
$ ./todo files/*.cpp  → file line tag text 的 TSV（5 条命中），与 gcc 版 diff 为空；--counts 输出 `files=2 lines=10 hits=5 / TODO=2 FIXME=1 HACK=1 XXX=1` 也逐字节一致
```
体感：`ftlc -O3` 0.06 s vs g++ 0.84 s（**14x**），且产物静态无依赖；写「读文件—抽字段—出 TSV」这类 Agent 小工具，ftlc 一条命令就行。插件那条路（编译期读配置）适合「配置/数据固定、要类型检查」；代价是多一个自建 `ftlc-plugins` 二进制。
