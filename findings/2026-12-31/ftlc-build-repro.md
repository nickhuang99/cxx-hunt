# FTLC 0.5.8 官方 bootstrap 流程复现（HP，2026-12-31 03:3x CST）

目标：照 `docs/build.md` 完整重做 0.5.8（stage1 → rtmemo → mkembed --rtmemo → stage2 → stage3 → cmp），
看 stage2 的 sha256 能否 == 官方 `ftlc-x64-linux`（checksums.txt：`7a42053ffcecd6fb8678ac6d4de20aae0207e3a4b525f4bb9abcbdeaf09efe13`，30,288,192B）。
另测 g++ 做 stage0 的第一推动支线。

## 一、seed = 0.5.7 stage1（用上一版 ftlc 当第一推动）

源码：`git archive 0.5.8`（tag 5028e2fc99af1d34d73efc2f833dcba5f1f20f1d）→ `/mnt/sda2/clangdev/ftlc-0.5.8/tree`。
脚本 `/mnt/sda2/clangdev/ftlc-0.5.8/build-official-flow.sh`，日志 `flow.log`（03:29:15 → 03:29:47，32 秒）。

| 步骤 | 命令（照 build.md） | 结果 |
|---|---|---|
| 1 mkembed/mkimage | 0.5.7 stage1 编 `src/tools/mkembed.cpp`、`mkimage.cpp`；`mkembed src build/gen`；`mkimage … libimage_embed.cpp` | OK |
| 2 stage1 | `ftlc -std=c++23 -O3 -Wall -Wextra -Wno-unused-parameter -Isrc -Ibuild/gen src/unity.cpp -static -o build/stage1` | **28,891,840B，sha256 `46029b0f9d890503b908911ca027ac2b569f7a09fd4881f755512c2955ac6460`** |
| 3 rtmemo record | `for f in src/tools/train/*.c src/tools/train/*.cpp; for o in -O0 -O3; FTLC_RTMEMO_RECORD=… FTLC_NOCACHE=1 build/stage1 $o $f -o /dev/null` | n=102（53 文件 × 2 档） |
| 4 mkembed --rtmemo | `build/mkembed --rtmemo build/rtmemo build/gen` | `rtmemo: 2992 functions (1591 codes, 1311696 bytes; 0 keys with two codes left out)`；`rtmemo.inc` 4,734,946B |
| 5 memo | `memo=-DFTLC_RTMEMO_IMAGE=$(sha256sum build/gen/rtmemo.inc \| cut -c1-64)` | `edffa382e23a7b3f167ec8e06b7e88be7b26cd5bef6475a2a4c73b2e9746ca01` |
| 6 **stage2** | `build/stage1 $flags $memo -Isrc -Ibuild/gen src/unity.cpp -static -o build/stage2` | **30,288,192B，sha256 `7a42053ffcecd6fb8678ac6d4de20aae0207e3a4b525f4bb9abcbdeaf09efe13` == 官方！** |
| 7 stage3 + cmp | `build/stage2 $flags $memo … -o build/stage3`；`cmp build/stage2 build/stage3` | stage3 同 sha；**cmp identical** |

**结论 A：stage2 sha256 == 官方 `7a42053f…09efe13`（30,288,192B），逐字节相同。官方流程 = docs/build.md 这条链，可完全复现。**

## 二、seed = g++ 做 stage0（第一推动支线）

脚本 `/mnt/sda2/clangdev/ftlc-0.5.8/build-stage0-flow.sh`，日志 `flow-stage0.log`（03:31:48 → 03:39:31，约 8 分钟）。

1. **g++ 14.4.0 不行（实测）**：`/mnt/sda1/gccdev/gccs-install/14.4.0/bin/g++ -std=c++23 -O0 -w … src/unity.cpp -static -o build/stage0`
   → **ICE：`src/front/sema_library.cpp:4285:42: internal compiler error: Segmentation fault`**（-O0）。另：g++ 14.4.0 配 gcc16 的 libstdc++ 头（`-isystem …/16.2.0`）会先报 `basic_string::substr` 重载冲突（混头）；不混头（用自带 14.4.0 头）才走到上面的 ICE。build.md 写「GCC 14 or later」，但本机 14.4.0 实测**不能**做 0.5.8 的 stage0。
2. **g++ 16.2.0 成功**：`/mnt/sda1/gccdev/install/bin/g++ -std=c++23 -O0 -w -isystem …/16.2.0 … src/unity.cpp -static -o build/stage0`
   → stage0 `ftlc 0.5.8 (x64-linux)`，**66,700,600B，sha256 `ebc78f558d1727e93f8529b3374f7a965b28cf85a29350d9d7766a25145c9a6a`**。
3. stage0 编 stage1 → **28,891,712B，sha256 `42a0a6e045e95682618e0440835d3073a570cc35c48dd0d0ac0d4aee6ad1d840`**（与 seed=0.5.7 的 stage1 不同 sha，差 128B —— seed 不同产物不同，但**行为等价**）。
4. rtmemo record（同样 n=102）→ `rtmemo: 2992 functions (1591 codes, 1311696 bytes; 0 keys with two codes left out)` → **memo 同样是 `edffa382…4ca01`**（rtmemo.inc 内容与 seed 无关）。
5. stage1($memo) → stage2：**sha256 `7a42053f…09efe13`，30,288,192B == 官方**。

**结论 B：第一推动换 g++ 16.2.0（GCC ≥ 14 但 14.4.0 不行）造 stage0 后，走到 stage2 仍是官方 sha —— 官方二进制与 seed 无关（reproducible from source at the stage2 level）。**

## 三、一句话结论

- **我们之前「只做到 stage1」不是做错，是做少了**：缺 rtmemo 预编译缓存 + stage2 重编（+30.3MB vs 28.9MB 的 ~1.4MB 差），补上后 stage2 **sha 与官方完全一致**（两条 seed 路径都一致）。
- **官方第一推动**：docs/build.md 写「GCC 14 or later」（有现成 ftlc 就用上一版当 seed）；实测本机 **g++ 14.4.0 在 unity.cpp 上 ICE**，**g++ 16.2.0 成功**。官方实际用哪个 GCC 小版本做 stage0 未在仓库写明（checksums 只给产物），**从结果看 seed 不影响 stage2 sha**。
- 官方无 reproducible 声明，但我们实测 stage2 逐字节可复现（stage2==stage3，两条 seed 同 sha）。

## 四、版本表：官方 Release 当 seed 重走（2026-12-31 04:0x–04:3x，bootstrap-ftlc.sh 全自动）

| 版本 | seed | stage2 sha256（复出） | 官方 checksums.txt | 结果 | cmp stage2/stage3 | 耗时 |
|---|---|---|---|---|---|---|
| 0.5.8 | 0.5.7 stage1（本地） | `7a42053ffcecd6fb8678ac6d4de20aae0207e3a4b525f4bb9abcbdeaf09efe13` | 7a42053f…09efe13 | **OK** | identical | 49s |
| 0.5.8 | g++ 16.2 stage0 | 同 7a42053f… | 同上 | **OK** | identical | ~8m |
| 0.5.7 | 官方 0.5.6（download:0.5.6 → 校验 91c97fe1…） | `b8077dbda8b938508c9f225ef264512b1f9ce184f72baf5b6abd67557f0de793` | b8077dbd…0de793 | **OK** | identical | 84s |
| 0.5.6 | 官方 0.5.5（download:0.5.5 → 校验 2d10f303…） | `91c97fe194d2c23e0bd867b0983c1918a4f867c1cc067c904f2a988d5a6b2004` | 91c97fe1…b2004 | **OK** | identical | 59s |
| 0.5.5 | g++ 16.2 stage0（无上一版，gxx 支线） | `2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7` | 2d10f303…e6ab7 | **OK** | identical | 456s |

官方 x64-linux sha 表（从各版本 checksums.txt 取，2026-12-31 实测）：
0.5.5 `2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7`（29,341,088B）、
0.5.6 `91c97fe194d2c23e0bd867b0983c1918a4f867c1cc067c904f2a988d5a6b2004`（29,448,416B）、
0.5.7 `b8077dbda8b938508c9f225ef264512b1f9ce184f72baf5b6abd67557f0de793`（30,171,648B）、
0.5.8 `7a42053ffcecd6fb8678ac6d4de20aae0207e3a4b525f4bb9abcbdeaf09efe13`（30,288,192B）。

## 五、全自动脚本 `tools/bootstrap-ftlc.sh`（milestone）

- 调用：`tools/bootstrap-ftlc.sh --version 0.5.8 --seed auto|download:0.5.7|/path/to/ftlc|gxx [--out DIR] [--work DIR] [--json FILE] [--check]`
- 无手工步骤：source（git archive tag，本地镜像 `/home/nick/work/ftlc-upstream`；没有则 GitHub tarball）→ seed 解析（auto/download/路径/gxx；download 会下官方 x64-linux 并**校验 checksums**）→ mkembed/mkimage → stage1 → rtmemo（train/*.c|*.cpp -O0/-O3）→ `mkembed --rtmemo` → `memo=-DFTLC_RTMEMO_IMAGE=sha(rtmemo.inc)` → stage2 → stage3 → `cmp` → `--check` 比官方 sha（内置 4 版本表，缺则拉 checksums.txt）。
- gxx 支线：自动探 g++ 版本，**< 15 就跳过**并写明原因（实测 g++14.4.0 在 0.5.8 unity.cpp ICE，sema_library.cpp:4285）；>=15 用它造 stage0 再走 stage1。
- 输出：`<out>/result.json`（version, seed{kid,path}, steps[] 每步 sha256/size/note, stage2_sha256, official_x64_sha256, check OK|DIFF, diagnosis, cmp_stage2_stage3, elapsed_seconds）、`steps.tsv`、`ftlc-<ver>-stage2`、`ftlc-<ver>-stage1`。
- **实测跑通**：`tools/bootstrap-ftlc.sh --version 0.5.8 --seed /mnt/sda2/clangdev/ftlc-0.5.7/ftlc-0.5.7-stage1 --out /tmp/t1204/boottest --check`
  → `[bootstrap] version=0.5.8 seed=binary stage2_sha=7a42053ffcecd6fb8678ac6d4de20aae0207e3a4b525f4bb9abcbdeaf09efe13 check=OK cmp=identical elapsed=49s`，rc=0。
- 另实测 `--seed download:0.5.6`（0.5.7 版本）与 `--seed download:0.5.5`（0.5.6）自动下载+校验+复出官方 sha（见版本表）。
