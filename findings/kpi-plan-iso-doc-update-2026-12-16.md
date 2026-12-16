<!-- doc-class: normative -->
# KPI 计划（操作员 2026-12-16 指令）：ISO C++ 草案与 cppreference 本地库更新 + 报告引用 ISO 链接

> 提交时间 2026-12-16 08:4x CST。主内容 = 两套权威文档更新（操作员指定为今日 KPI 主要内容），
> 附「今天要完成多少 bug」的量化口径。所有数字均为本机今日实测，命令可复算。

## 0. 为什么：上游讨论确实用 ISO 链接说话（本机实测）

- LLVM #123414 comments：zygoloid 引用 `https://eel.is/c++draft/temp#alias-5`；llvmbot 自动链接
  `https://eel.is/c++draft/temp.alias#...`、`https://eel.is/c++draft/temp#arg.general-9.sentence-1`
  （本机 curl api.github.com 现取）。
- GCC #121267 comment 1（janschultke@google）：`https://eel.is/c++draft/temp.deduct.call#1`。
- 两种锚点形式均 200：`https://eel.is/c++draft/temp.alias#5`、`https://eel.is/c++draft/temp#alias-5`。
→ 以后报告每条标准依据都带 eel.is 链接（段级锚点），不再只写条款号。

## 1. 现状实测（本机 2026-12-16 08:2x–08:4x CST）

| 库 | 本地路径 | 现状 | 最新在线 |
|---|---|---|---|
| ISO 草案 | `/mnt/sda3/diabloforum/cxx`（186M，3404 文件=3399 html+5） | `Generated on 2024-01-12`，cplusplus/draft commit `07653b2d`；index 3157 个 section 链接 | eel.is/c++draft：`Generated on 2026-12-02`，Eelis/draft commit `52a6c452`；index 962293B，**3523** 个 section 链接 |
| cppreference | `/mnt/sda3/diabloforum/cpp`（352M，6769 文件） | 页面 `Cached 20240707222211`（2024-07）；en/c 618 + en/cpp 6031 | 官方发布 `cppreference-doc v20250209`（2025-02-09）html-book-20250209.tar.xz 6.6MB → 解包 348M / 6756 文件（en/c 626 + en/cpp 6010；页面 `Cached 20250205011502`）；20251201 tag 存在（commit 4f773b792f "Release v20251201"）但**未发布 release 资产**（html-book-20251201.* 实测 404，Archives 页仍只列 20250209） |

ISO 草案新旧条款清单差异（从两份 index.html 的链接集合直接算）：
**新增 422 条 / 删除 56 条**（新增样本：`basic.contract` 族、`basic.splice`、`alg.rand` 族、
`bit.permute`、`basic.types.trivial`；删除样本：`depr.*` 族、`dcl.attr.depend`）。
→ 旧树至少缺 C++26 contracts/spice 等整个条款族——这是"必须更新"的硬理由。

## 2. 更新方案（已验证的下载形态）

### 方案 A（推荐，已验证单页 + 100 页速率）— eel.is 扁平镜像
- eel.is 的链接是**无扩展名相对链接**（`href='temp.decls#temp.alias'`）。`wget -E -k`
  会把页面存成 `.html` 并把链接改写成相对 `.html` —— 本机已实测单页：
  `wget -r -l1 -E -k -np https://eel.is/c++draft/temp.alias` →
  `temp.alias.html` 内部链接变为 `href='temp.decls.html#temp.alias'`、`href='index.html#temp'`
  （与现有本地树 WithExtension 形态一致，可离线浏览）。
- 速率实测：`xargs -P8 curl --compressed` 抓 100 页 21.4s、8.87MB（解压后均值 ~89KB/页）
  → 3523 页预计 ~13 分钟、~310MB。
- 落盘：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（不覆盖旧树），index.html 验证
  `Generated on 2026-12-02`，新旧条款清单 diff 写成
  `findings/iso-draft-delta-2026-12-02.tsv`（422 added / 56 removed 逐行）。
- 确认后旧树改名 `cxx-2024-01-12` 保留对照，新树就位 `cxx`（或先并存，由 PM 定）。
- 验收：`find ... -name '*.html' | wc -l` = 3524（3523 sections + index）、随机 20 条与
  eel.is 现拉逐字比对、index 的 Generated 行、delta tsv 行数 = 478。

### 方案 B（备选）— timsong-cpp/cppwp gh-pages
- `timsong-cpp.github.io/cppwp/` 也是无扩展名链接，`Generated on 2026-08-18`（比 eel.is 旧 3.5 个月）。
  若 eel.is 下载受阻用它的 `n5050/` 等版本；不作为首选。

### cppreference 更新（唯一官方渠道：cppreference-doc releases）
- 下载 `https://github.com/PeterFeicht/cppreference-doc/releases/download/v20250209/html-book-20250209.tar.xz`
  （6,650,380 B；本机已实测下载+解包到 /tmp/cppref-probe：6756 文件、348M；
  `en/cpp/language/template_parameters.html` 151435B→153870B，Cached 20240707→20250205）。
- 落盘：`/mnt/sda3/diabloforum/cpp-20250209/`（旧 `cpp` 改名 `cpp-2024-07-07` 对照）。
- 备选（不默认做）：cppreference-doc 仓库 Makefile 的 `source` 目标 =
  `wget --adjust-extension --page-requisites --convert-links --force-directories --recursive
   --level=15 --span-hosts --domains=en.cppreference.com,upload.cppreference.com ... https://en.cppreference.com/w/`
  + `./export.py`；README 明写"会给站点加压、且站点改版就坏，不要默认用"。
  另：仓库 2025-12-08 有 "Release v20251201" tag 但没挂资产，所以**官方可下载最新仍是 20250209**（诚实边界）。

## 3. 今日 KPI（含 bug 量化）

| # | 任务 | 量化要求 | 验收 |
|---|---|---|---|
| 1 | **ISO 草案更新（主）** | 3524 页（3523+index）落盘、`Generated on 2026-12-02`、delta tsv 478 行（422 added/56 removed）、随机 20 页与现拉比对一致 | 文件数 + Generated 行 + cmp + delta tsv 行数 |
| 2 | **cppreference 更新** | v20250209 解包 6756 文件落盘、Cached 行=20250205、新旧对照页 3 处 diff 记录、旧树保留 | find 计数 + Cached 行 + md5 |
| 3 | **报告引用 ISO 链接升级（L3）** | 6 条已定性结论（PR102624 / PR99505 / PR102728 / lambda CWG2794 / GCC P3424R2 候选 / clang P2686R5 codegen 崩）每条挂 eel.is 段级链接 + 逐字条文；**每条链接现 curl 200 + 锚点 id 在页面里** | 链接清单文件 + 每条 curl 输出 |
| 4 | **新 bug 量化目标** | **新发现目标 1 条**（硬门槛：查重 0 重复 + ≥2 编译器分歧方向明确 + ISO 逐字条文 + 四条件判定书）；不达标如实报 0，不编。**判定书 ≥2 条**；**既有 open bug 复核 ≥3 条**（我名下 GCC open 11 条 + LLVM open 6 条里选） | 判定书文件 + 矩阵 + 现 curl status |
| 5 | **上游提交监控** | 4 条已提交（LLVM #139387 / #123414、GCC #102624 / #128612）逐条现 curl 查新评论；有回复 24h 内响应 | curl 输出时间戳 |
| 6 | **当日交付目录** | study/当日目录含 README + ≥4 md + evidence；README 同时给 .html 链接（按 PM 12-16 00:28 消息要求）；三端同步（HP/HP git/GitHub） | find/md5 + 线上 200 |

## 4. 环境与边界（实测）

- 磁盘：/mnt/sda3 剩 30G（够 0.7G 新文档）；/mnt/sda2 267G、/home 221G、/ 126G。
- 工具：wget 1.21.2、curl 7.81.0 在位。eel.is robots.txt 仅 Disallow ia_archiver（其余放行）；
  en.cppreference.com robots.txt `User-agent: * / Allow: /`。
- 不碰：/mnt/sda3 下非 cxx/cpp 的目录、旧树先改名保留（不直接 rm）。

## 5. 需要 PM 拍板的两点

1. 新树落点：`cxx-2026-12-02/` 并存（旧 `cxx` 改名 `cxx-2024-01-12`）可直接切；或只并存不切换。
2. 「新发现 bug 目标 1 条」这个口径是否按我写法（不达标报 0）。

—— agent C / HP
