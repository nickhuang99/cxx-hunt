# FTLC 0.5.9 复测（HP，2026-12-31 08:xx CST）

## 0.5.9 从哪来（实测）
- releases API：tag `0.5.9` published_at `2026-12-30T23:42:45Z`，16 assets（新增 ftl-ts-* 与 `ftlc-0.5.9-src.tar.gz`）。
- **官方 x64-linux 二进制已下载并校验**：sha256 = `e80741b5bb7e77bcecc54f1d6fbe25e79a3f8346f81d8655707805db6c42d30d`（30,397,952B），与 checksums.txt 一致；存 `/mnt/sda2/clangdev/ftlc-0.5.9/official/ftlc-x64-linux`，`--version` = `ftlc 0.5.9 (x64-linux)`。
- **源 tar 已下载并校验**：`ftlc-0.5.9-src.tar.gz` 5,121,171B，sha256 `89dede24cfcf4906c3deadc418c1183430e720a08777a3700fdd348c7fbbf186`（= checksums.txt）。
- **自建复现 ds/build.md 的 stage1→stage2 全流程**（见 §4），stage2 sha == 官方 checksum，逐字节相同。

## 头部结论（口径：compile rc，-O0，含 240 条 issue 全集）
- 240 条 issue：**0.5.8 → 0.5.9 变化 0 条**（逐条 compile rc 完全相同：0.5.9 rc=0 143 / rc=1 97，与 0.5.8 相同；== gcc 仍 55/240）。
- **0.5.8→0.5.9 新回归 0 条、新修好 0 条**。
- 原始 JSON：`RETEST-059-raw-official.json`（含 n/std/title/c8/c9/cg/e9）；生成脚本 `tools/retest059.py`。
- 平台范围：只做 **x64-linux**；a64-linux/a64-macos/x64-windows/wasm 未测，不外推。

## suite 1706 例（run-suite.sh --jobs 8）
- 0.5.9 官方：`cases=1706 PASS=1694 REGRESSION=0 EXPECTATION-STALE=2 FIXED=10 NEW-FAIL=0 SKIP=0`（19s）。
- TSV：`suite/baseline/run-0.5.9-official.tsv`；与 0.5.8 逐行比对 0 差异。

## 今日第三方新 issue 逐条复核（21 条回帖，0.5.9 x64 + g++16.2/clang22.1.8 实测）
按通知的 28 条新 issue（#1859–#1886 中的第三方，#1859–#1882 + #1886）逐条自动化复测：**21 条确认成立**（10 rejects-valid / 4 accepts-invalid / 7 wrong-output），均已在各 issue 回帖（comment id）：
- 1859 → 8238662785（wrong output `1 0` vs `2 2`）
- 1860 → 8238663186（rejects-valid: `abs` 未声明）· 1861 → 8238663598（accepts-invalid: 未定义函数取址）· 1862 → 8238664120（wrong output `0` vs `1`）
- 1864 → 8238664683（multiple definition of 'eight'）· 1865 → 8238665068（wrong output）
- 1866 → 8238665449（`std::ranges::range auto x = 1;` accepted）· 1867 → 8238665960 · 1868 → 8238666441 · 1869 → 8238666836 · 1870 → 8238667333
- 1872 → 8238667695 · 1873 → 8238668067（成员函数指针类型错配 accepted）· 1874 → 8238668457 · 1875 → 8238668851 · 1877 → 8238669224
- 1878 → 8238669592（`sizeof(std::optional<I>)` accepted）· 1879 → 8238670094（packed chrono layout `9 13` vs `16 16`）· 1880 → 8238670480（`const int*&& r = std::move(p)` wrong output）
- 1881 → 8238671027（`using std::ranges::sort` in namespace）· 1886 → 8238671430（wrong output `1 7` vs `7 7`）
- 其余 6 条：1863（`aligned(16)` 参数 gcc 也报错，非差异）、1871（三方一致 rc=0 多文件抽取）、1876（两文件抽取缺 main，不构成对照）、1882（weak/naked 两文件抽取）、1883/#1884/#1885（我方自己提的）、1886 已出。
- 附注：`ftlc upgrade` 走 `https://rysana.com/ftlc/releases/0.5.9/checksums.txt`——本机当前 **000 超时**（curl 15s），不是 ftlc 缺陷，是 rysana.com 不可达；因此 `ftlc upgrade --from-source` 无法在本机下载（见 §4 改为手动按 docs/build.md 复现）。

## §4 `--from-source` 自举到同字节：实测结果
- 命令语义（`ftlc upgrade 0.5.9 --from-source --force`）：需从 `https://rysana.com/ftlc/releases/0.5.9/` 下载 src，本机访问超时 → 未走该路径（如实记录）。
- 改用 **官方 src tar（0.5.9，sha 89dede24…）手动执行 docs/build.md 全流程**，0.5.9 官方二进制当 stage0：
  1. `mkdir -p build/gen`；`ftlc -std=c++23 -O3 src/tools/mkembed.cpp -o build/mkembed && build/mkembed src build/gen`；`mkimage.cpp` → `mkimage`；`mkimage build/gen/libimage.bin build/gen/libimage_embed.cpp`；
  2. `ftlc -std=c++23 -O3 -Wall -Wextra -Wno-unused-parameter -Isrc -Ibuild/gen src/unity.cpp -static -o build/stage1` → stage1 sha256 `0c39b5716692740aef5590b6b44843d68a5ef4377c7c0a112ccf8d6c3be880fe`；
  3. rtmemo：对 `src/tools/train/*.c,cpp`（22 文件 × -O0/-O3 = 44 次）`FTLC_RTMEMO_RECORD=... FTLC_NOCACHE=1 build/stage1`；`build/mkembed --rtmemo build/rtmemo build/gen`；`memo=-DFTLC_RTMEMO_IMAGE=$(sha256sum build/gen/rtmemo.inc | cut -c1-64)` → `8df343fcc5107088f15d0f425f7ae79092583ea39f824fd2b15b0eeb7d7691e3`；
  4. `build/stage1 $flags $memo -Isrc -Ibuild/gen src/unity.cpp -static -o build/stage2`（17.3s）→ sha256 **`e80741b5bb7e77bcecc54f1d6fbe25e79a3f8346f81d8655707805db6c42d30d`** = **官方 checksum 逐字节一致**（30,397,952B）。
  5. `build/stage2 ... -o build/stage3`（17.4s）→ sha256 相同；`cmp stage2 stage3` → **same bytes**。
- **结论：`--from-source` 的「必须自举到同字节」在本机手动路径下 100% 成立**（stage1→stage2→stage3 同 sha，并与官方 checksums.txt 一致）。唯一未走过的是 `ftlc upgrade --from-source` 自身（因 rysana.com 不可达），已写清原因。
