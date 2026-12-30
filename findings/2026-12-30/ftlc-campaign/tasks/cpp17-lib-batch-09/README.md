# cpp17-lib-batch-09 — FTLC C++17 algorithm/numeric 成员三方实测（20 条）

来源：`../cpp17-lib-batch-09.features.txt`（cppreference since-cxx17 成员表，algorithm/numeric 过滤后 20 条）。

- 三方：ftlc 0.5.5（`FTLC_NOCACHE=1`，独立沙盒）/ gcc 16.2.0（`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`）/
  clang 23.1.7（`-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 ... -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`）
- 统一 `-std=c++17 -O0`。
- 复现：`python3 run_batch.py [feature-id...]`（脚本见本目录；逐命令在 `<id>/cmd.txt`，三方矩阵+输出在 `<id>/result.txt`）。
- 汇总：`batch-result.tsv`（20 行、无表头、9 列：feature_id feature paper gcc_cc clang_cc ftlc_cc run_same verdict note）。
- 判定四态：支持 / 拒绝 / ftlc-unsupported / DIFF（gcc=clang 但 ftlc 异）。

## 结果：16 支持 / 4 DIFF / 0 拒绝 / 0 ftlc-unsupported

- **16 支持**：01-math-special-functions, 04-reduce, 05-transform-reduce, 06-inclusive-scan, 07-exclusive-scan,
  08-transform-inclusive-scan, 09-transform-exclusive-scan, 11-is-execution-policy, 12-execution-policy-objects,
  13-execution-policy-types, 14-for-each-n, 15-sample, 16-clamp, 17-execution-policy-classes,
  18-execution-policy-objects-usage。
- **4 DIFF**：
  - 02-gcd / 03-lcm：主用例三方一致；最小复现 `probe_bool.cpp`（`std::gcd(true,false)` / `std::lcm(true,true)`）
    gcc=clang cc=1 vs ftlc cc=0 → **known #1046（open）**，no new issue（issue-draft.md + dedup-search.txt）。
  - 10-ranges-sort：`std::ranges::sort` / `<ranges>` 是 C++20（P0896R4），gcc=clang 在 -std=c++17 拒绝，
    ftlc 接受（`__cplusplus=202302` 恒、docs/differences.md:33-35 声明 -std<c++26 按 C++23 编译）→ DIFF，
    家族 #1365/#1233/#1330/#1329；查重 0 命中 → issue-draft.md。
  - 19-assoc-laguerre / 20-assoc-legendre：case.cpp 三方一致；`probe_long_double.cpp`（`std::assoc_laguerrel` /
    `std::assoc_legendrel`）gcc=clang cc=0 vs ftlc cc=1 undeclared → rejects-valid；实测扫描 69 个特殊函数名，
    ftlc 缺 15 个 `*l`（long double）重载，gcc=clang 全部提供；查重 0 命中 → issue-draft.md。
- 15-sample 的 `probe_seeded_seq.cpp`（同种子 sample 序列 gcc=clang `4,7,10` vs ftlc `4,8,9`）属 ftlc
  documented 差异（docs/differences.md: seeded sample/shuffle 值不同），不判 DIFF。

## 备注
- `10-ranges-sort` 在清单里被标成 C++17（cppreference `algorithm/ranges/sort` 页面是 C++20 条目误入 since-cxx17
  过滤表）；按清单照测，判定以事实为准。
- 最小复现：`02-gcd/probe_bool.cpp`、`03-lcm/probe_bool.cpp`、`10-ranges-sort/case.cpp`、
  `19-assoc-laguerre/probe_long_double.cpp`、`20-assoc-legendre/probe_long_double.cpp`；
  `dedup-search.txt` 为 GitHub search API 实录（匿名，约 10-13s 间隔，中途一次 429 已重试）。
