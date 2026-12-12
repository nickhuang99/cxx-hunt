<!-- doc-class: normative -->
# DATA-MANIFEST — study/2026-12-13 交付数据清单

**日期**：2026-12-13（当日实测当日交付）
**落点**：HP `/home/nick/diabloforum/study/2026-12-13/` → 同步 sager 同名路径。

## 一、文件清单（字节 + MD5）

| 文件 | 字节（本次提交实测） | MD5（两端一致，报前实测） | 内容 / 来源 |
|---|---|---|---|
| `01-gcc-accepts-invalid-evidence.md` | 6610 | `0077379f25d9423837e84ed9a48b073b` | 实测记录（evidence record）：7 条上游报告的本机编译结果 + 逐字 ISO 条文 + 官方状态抄录，不含 bug 成立判定 / 本人实测+抄录 |
| `DATA-MANIFEST.md` | 见交付回执（自描述文件，写自身会循环） | 见交付回执（同上） | 本清单 |
| `examples.tsv` | 3507 | `4cbb10a78303943322430be577b62e5c` | 7 用例 × 4 编译器 = 28 格 + 表头（8 列，同 12-11 格式）/ 本人当日实测 |
| `examples/`（7 个 case-*.cpp） | 121267:120 / 122738:46 / 123030:126 / 123305:27 / 128317:23 / 128321:25 / 128323:106 | 逐 cpp md5 见目录内 | 7 个最小复现（5 条 Bugzilla comment 原文 + 2 对照）/ 上游用例原文 |
| `divergents.tsv` | 368 | `f90da8c5e33d284f766cbed1e3754b65` | 5 行（表头+5 主用例），每用例 4 编译器 rc + 是否分歧；另 2 排除用例的 rc 在 examples.tsv / 本人当日实测 |
| `compilers.tsv` | 6555 | `1e1be4e642064aece5c0ee4237a37dcb` | 15 编译器登记（HP cxx-hunt 副本）/ 已有登记表 |

**以上除 manifest 自身外，字节与 MD5 均为 2026-12-13 本次提交时对四个稳定文件的当场 `stat` / `md5sum` 实测值**；manifest 自身写死会循环，以交付回执的回读值为准。

## 一·补、归属与口径（重要）

- 全部用例来自**现存上游报告**，发现权归原 reporter：128323/128317 是 `652023330028@smail.nju.edu.cn`（2026-10-30）；121267 是 `janschultke@googlemail.com`（2025-07-28）；我**没有发现或提交任何新 bug**。
- 口径（以官方状态为准）：**实测记录 7 条 / 其中官方已确认(NEW) = 0 / 上游 UNCONFIRMED = 6（128323/128317/121267/128321/123305/122738）/ 官方已确认历史 bug 引用 = 1（#87841，NEW）**。128323/128317 的准确描述是"本机复现、上游 UNCONFIRMED、官方未认定"——认定权只属官方管理员，本记录不判定 bug 成立。121267 因 maintainer pinskia "3 out of 4 accept"、clang 3.8 才改、reporter 自认可能 clang 错，标"争议未定"。

**examples.tsv 里 7 个用例逐条定性（一行一条，不只写三个）**：

| 用例 ID | reporter / 日期 | 定性 |
|---|---|---|
| 128323 | `652023330028@smail.nju.edu.cn` / 2026-10-30 | 本机 rc=0/0/1/1（gcc 接受、clang 拒）；`[class.static.data]/4` 原文见实测记录；**上游 UNCONFIRMED，官方未认定** |
| 128317 | `652023330028@smail.nju.edu.cn` / 2026-10-30 | 本机 rc=0/0/1/1（gcc 接受、clang 拒）；`[dcl.init.general]/12` 原文见实测记录；**上游 UNCONFIRMED，官方未认定** |
| 121267 | `janschultke@googlemail.com` / 2025-07-28 | 本机 rc=0/0/1/1；**争议未定**：3/4 编译器（含 EDG、旧 clang）接受，maintainer pinskia 异议，CWG 未定；上游 UNCONFIRMED |
| 128321 | `652023330028@smail.nju.edu.cn` / 2026-10-30 | **对照（已部分修复）**：本机 gcc11=0、gcc16=1（已修）；"trunk 17 回归"是上游 reporter 陈述、本机未测 trunk |
| 123305 | 上游 reporter / 2025-12-26 | **对照（非分歧）**：本机四编译器全 rc=1（全拒），不构成 gcc 分歧 |
| 122738 | `janschultke@googlemail.com` / 2025-11-18 | **不复现**：本机四编译器全 rc=1，未复现 reporter 所述 gcc 接受（配置/头版本差异） |
| 123030 | `richard-gccbugzilla@metafoo.co.uk` / 2025-12-06 | **对照（已修）**：gcc11=0 历史缺陷，gcc16=1 已修，clang 全拒；不算今天新增 |

## 二、examples.tsv 格数统计

```
总格数 = 28（7 用例 × 4 编译器）
有值格 = 28（rc=0 九格、rc=1 十九格）
NOT_RUN / ERROR_NOT_JUDGED = 0
```

## 二·补、两条排除用例

122738（四家全拒，本机不复现 reporter 所述）与 123030（gcc11 接受、gcc16 拒绝）追加为对照，共 8 格；四者都不算"我的新 bug"：122738 不复现、123030 已修、121267 争议未定。详见实测记录第一、三节。

## 三、数据来源与可复现性

- **全部 28 格当日真跑**：统一 `-std=c++17 -pedantic-errors -fsyntax-only`，clang 显式 GCC11 头路径。逐格 rc 见 examples.tsv，错误信息前 60 字存 first_output 列。
- **复现命令**（每格）：`<编译器> -std=c++17 -pedantic-errors -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -fsyntax-only examples/case-<id>.cpp`；编译器绝对路径见 compilers.tsv。
- **实测记录里的三条 ISO 条文**（[class.static.data]/4、[dcl.init.general]/12、[temp.deduct.call]/1）均为本人 curl `https://eel.is/c++draft/<clause>` HTTP 200 后逐字摘录，可回查（只引用原文，不替管理员判定适用性）。
- **未在交付目录的**：128321 "trunk 17 回归"是 reporter 陈述（本机只测 gcc11/gcc16，未测 trunk），实测记录已把"上游说法"与"我方实测"分栏；上游 comment/REST 原文取自 gcc.gnu.org/bugzilla/rest，未存本地快照（可在线重取）。

## 四、这批数据能复现哪些结论

- 实测记录表格（7 条的本机四编译器 rc）—— 全部由 examples.tsv 对应格支撑，逐格可复跑；官方 status 来自 REST 实时抄录。
- 7 个最小复现源码 —— examples/ 下逐字节保存，与上游 godbolt/comment 一致。
- 结论"gcc 单方面接受非法程序"的核心证据（gcc rc=0、clang rc=1）在数据中逐格可见，不只靠读文章相信。
