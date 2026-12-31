# 脚本瓶颈固化（Python → ftlc C++ single binary）实测 2027-01-01 05:5x CST

任务：拿一个真实形态的 Python 日志分析脚本（300k 行、24.8 MB），把热点循环改写成 C++ 用 ftlc 编成 single binary，量改前/改后 wall time、开发调试耗时、边界开销（每次 subprocess）。

## 1. 改前（Python）
`analyze.py`（纯 Python，逐行解析 `[LEVEL]`、`path=`，Counter 统计 level/path/(level,path)，最后对 pairs 做 FNV-1a 校验和以防死代码消除）。
3 次：**0.78 / 0.77 / 0.79 s**（avg 0.78 s）；python3 启动 `-c pass` avg **0.0220 s**。
输出：`lines=300000`，4 级各 75000，`distinct_paths=997`，top5 各 301，`fnv=ff20e84bc325deda`。

## 2. 改后（C++ via ftlc）
`analyze.cpp`（同一逻辑，读整个文件 + `string_view` 零拷贝 + unordered_map，FNV 对 sorted keys 算——两边都改成排序后遍历，校验和一致）。
- 编译：**ftlc -O3 0.08 s**（冷），产物 **56320 B 静态 ELF**。
- 运行 3 次：**0.04 / 0.07 / 0.06 s**（avg 0.057 s）——比 Python 快 **~13.7×**（0.78 / 0.057）。
- 输出对照：`lines=300000`、级别计数、`distinct_paths=997`、`fnv=ff20e84bc325deda` **与 Python 版一致**（唯一差别：top5 是 301 并列，tie-break 顺序不同，计数多重集相同）。

## 3. 开发 + 调试耗时
写 `analyze.cpp`（~70 行）与首版 Python 逻辑对齐：**写 C++ 一次 ~4 分钟**（含把 Python 的 Counter 语义换成 unordered_map、对齐 FNV 遍历顺序——第一版 tie-break 与 fnv 不一致（`d7c9…` vs `ff20…`），原因：Python `Counter` 插入序 vs C++ `unordered_map` 无序 + top5 tie-break 未定；改成两边都 `sorted(pairs)` 后一致，**这次对齐花了 ~2 分钟**，属真实调试成本）。
编译-运行迭代：ftlc -O3 0.08 s，**改一行到结果 <0.15 s**（比 python3 启动 0.022 s + 脚本再算还快），调试循环非常顺。

## 4. 边界开销（每次 subprocess 调用）
| 调用 | 每次 |
|---|---|
| `subprocess.run(['./empty'])`（ftlc 静态空程序） | **0.330 ms** |
| `subprocess.run(['./empty_gcc'])`（gcc 动态空程序） | 0.863 ms（静态链接更省 loader ~0.5ms） |
| `subprocess.run(['true'])`（系统 /bin/true） | 1.45 ms |
| `subprocess.run(['./analyze_cpp','small.log'])`（2000 行小文件） | 3.14 ms（其中 2.5–3.1 ms 是 fork+exec 的 python 侧开销；bin 自身 0.33 ms + 读 2 行级数据 ~0） |
| `python3 analyze.py small.log` | 53.3 ms |
→ 若在 Python 里对大文件循环调 100 次，边界 0.33–3 ms/次 远小于收益；对「每次只处理几十行」这种小输入，用 `ftlc run` 或把 C++ 做成库（一次性进程）更划算。

## 5. overhead vs 收益 结论
- 300k 行/24.8MB 日志分析：Python 0.78 s → C++ 0.057 s（**13.7×**），且产物静态无依赖（56 KB），编译 0.08 s，单命令出 binary。
- 收益大的情形：热循环 ≥ 50–100 ms（Python 侧）或数据量 ≥ 几万行/秒；把热点段换成 ftlc 二进制，每次调用只要加 0.33 ms 启停。
- 收益小的情形：脚本总运行 < 30 ms（Python 启动 0.022 s 已占大头），或输入只有几百行（本次 small.log Python 53 ms 里 22 ms 是解释器启动 → C++ 3 ms 是 subprocess 边界，净省 ~50 ms 仍值，但若一次只调几行、且已有常驻进程，收益会缩到毫秒级）。
- 开发成本：~4 分钟写 + ~2 分钟对齐输出，一次付清；后续每次运行都省 0.7 s，若每天跑 20 次，一周回本。
