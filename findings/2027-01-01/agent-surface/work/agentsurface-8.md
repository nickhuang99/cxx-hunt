
## 8. 脚本瓶颈固化（Python 热点段 → ftlc C++ single binary），PM 05:30 令；目录 `work/py-hot/`

**任务与输入**：`analyze.py` 逐行解析 300,000 行 / 24.8 MB 访问日志（24 字节/行级），统计 level、path、`(level,path)` 计数并算 FNV-1a 校验和（防死代码消除）。`genbig.py` 生成 big.log、`small.log` 前 2000 行。

| 项目 | Python 3 | C++ via ftlc 0.5.10 |
|---|---|---|
| 运行时间（big.log，3 次） | **0.78 / 0.77 / 0.79 s**（avg 0.78） | **0.04 / 0.07 / 0.06 s**（avg 0.057）→ **13.7×** |
| 编译 | — | `ftlc -O3 -o analyze_cpp analyze.cpp` **0.08 s**；56320 B 静态 ELF |
| 输出一致性 | `lines=300000`, levels 4×75000, `distinct_paths=997`, `fnv=ff20e84bc325deda` | **完全一致**（仅 top5 tie 301 并列顺序不同；两边都改 `sorted(pairs)` 后 fnv 一致——**首版不一致 d7c9… vs ff20…，对齐花 ~2 min**） |
| 启动开销 | python3 `-c pass` 0.0220 s | 空静态 binary 0.33 ms（gcc 动态空程序 0.86 ms；/bin/true 1.45 ms） |
| 每次 subprocess 边界 | — | `subprocess.run(['./empty'])` 0.330 ms；`['./analyze_cpp','small.log']` 3.14 ms（含 fork+exec 由 python 侧主导）；`['true']` 1.45 ms |
| 小输入对照 | `python3 analyze.py small.log` 53.3 ms | `./analyze_cpp small.log` ~0.3 ms（另加 2.5 ms python subprocess 开销） |

**开发+调试耗时**：写 `analyze.cpp`（~70 行，string_view + unordered_map）约 4 分钟；首次输出不一致（unordered_map 遍历序 vs Python Counter 插入序 + top5 tie-break）→ 改两边都按排序遍历后一致，调试 ~2 分钟。ftlc 编译 0.08 s，改一行到看结果 <0.15 s，迭代手感接近脚本。
**overhead vs 收益 结论**：① 收益大：Python 热循环 ≥50–100 ms 或数据 ≥ 几万行 —— 本次 0.78 s→0.057 s（13.7×），一次付 ~6 min 开发，每次调用只加 0.33 ms 启停；② 收益小：脚本总运行 <30 ms（python 启动 0.022 s 已占大头）或每次几十行输入且已有常驻进程 —— 此时 subprocess 边界 ~3 ms 会吃掉收益，应 `ftlc run` 或做成常驻/库；③ 编译 0.08 s + 静态单文件 = Agent 改一行立刻见结果的「类 JIT」手感，PM 的 6–105 ms 编译 / 80–120× 运行 / 0.4 ms 启动数字与本机量级一致（本机 13.7× 因为脚本里有文件 IO 与 dict 构建、非纯算术循环）。
