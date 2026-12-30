# lib-068..lib-071 复核与复跑校验记录（2026-12-30）

**对象**：`tasks/lib-068` `lib-069` `lib-070` `lib-071`（4 × 20 = 80 行，来自提交 `6ae58e64`，已在本地历史 `ae9eeaa` 之内）。
**结论**：内容完整 + 复跑 100% 一致；本轮补齐 2 个 DIFF 目录缺失的 `issue-draft.md` 并新增复跑脚本。

## 1. 落盘完整性核对（静态）

| batch | batch-result.tsv 行数 | 列数（awk -F'\t' NF!=9） | slug 目录 | 四件套 case.cpp/cmd.txt/result.txt/verdict.md 缺失数 | 判决分布 |
|---|---|---|---|---|---|
| lib-068 | 20 | 0 | 20 | 0 | 18 支持 / 2 DIFF |
| lib-069 | 20 | 0 | 20 | 0 | 20 支持 |
| lib-070 | 20 | 0 | 20 | 0 | 18 支持 / 2 DIFF |
| lib-071 | 20 | 0 | 20 | 0 | 19 支持 / 1 DIFF |

- tsv 的 slug 与目录名 100% 对应（无 tsv 无目录 / 无目录无 tsv）。
- tsv 的 gcc_cc/clang_cc/ftlc_cc 三列与各 `result.txt` 的 `## case.cpp` 块逐行一致（80/80）。
- DIFF 共 5 行，全部具备 `repro_min.cpp` + `dedup-search.txt`；本轮补 `issue-draft.md` 2 处（见 §3）。

## 2. 复跑校验（三方重新编译+运行，独立沙盒）

脚本：`tasks/lib100-wave1-06-tools/rerun_check.py`（复用 `driver.py` 的 compile_run：
ftlc 0.5.5 `FTLC_NOCACHE=1` / gcc 16.2.0（LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64）/
clang 23.1.7 + gcc16 头，统一 `-std=c++11 -O0`；mktemp 沙盒，中间文件不落工作树）。

```bash
cd findings/2026-12-30/ftlc-campaign/tasks/lib100-wave1-06-tools
python3 rerun_check.py lib-068 lib-069 lib-070 lib-071
```

- 覆盖：80 个 `case.cpp` + 5 个 DIFF 目录的 `repro_min.cpp` / `repro_user_class.cpp`（共 88 个源文件 × 3 编译器 = 264 项 cc/run/md5 比对）。
- 结果：`checked 264 mismatch 0 missing 0`（exit 0）—— 与已提交 `result.txt` 的 cc / run rc / stdout md5 逐项一致。
- 环境：ftlc 0.5.5 (x64-linux)、g++ (GCC) 16.2.0、clang version 23.1.7、Linux 5.15.0-185-generic。

## 3. 本轮修整

- `lib-068/13-utility-pair-get/issue-draft.md`、`lib-071/16-io-basic-iostream-operator=/issue-draft.md`：
  原 verdict.md 指向同候选（`12-utility-tuple-get` / `10-io-basic-istream-operator=`）的 issue-draft，
  但本目录没有该文件 → 补齐为 canonical 副本并把 Minimal repro 段换成本目录自己的 `repro_min.cpp`（pair / iostream 版），
  末尾注明 canonical 来源。
- `tasks/lib100-wave1-06-tools/rerun_check.py`：新增，可一键复跑 lib-068..lib-071（也接受任意 batch 参数）。

## 4. 5 条 DIFF 归类（与 wave1-060708-ACCEPTANCE.md 一致）

| 行 | 面 | 归类 |
|---|---|---|
| lib-068/12-utility-tuple-get | `std::get<T>(tuple)` C++14 N3421 在 -std=c++11 被接受 | 新候选（HP 记作 #1495-family 待判） |
| lib-068/13-utility-pair-get | `std::get<T>(pair)` 同上 | 同候选（同一缺陷面） |
| lib-070/10-io-basic-istream-operator= | `[class.protected]` 经 static_cast<Base&> 访问 protected 成员被接受 | 已提 #1616 |
| lib-070/12-io-basic-istream-operator= | 同上 | 同候选（#1616） |
| lib-071/16-io-basic-iostream-operator= | 同上 | 同候选（#1616） |

FTM 宏差归 known #701，未新增 issue。
