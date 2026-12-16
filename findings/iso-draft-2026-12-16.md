<!-- doc-class: normative -->
# ISO C++ 草案镜像与 cppreference 本地库更新（2026-12-16）

> 操作员 12-16 KPI 第 1、2 条。所有数字为本机实测（命令见文末可复算块）。

## 一、ISO C++ 草案（eel.is/c++draft）

| 项 | 旧 | 新 |
|---|---|---|
| 路径 | `/mnt/sda3/diabloforum/cxx-2024-01-12/`（由 cxx 改名） | `/mnt/sda3/diabloforum/cxx-2026-12-02/` |
| Generated | 2024-01-12（cplusplus/draft 07653b2d） | **Generated on 2026-12-02**（Eelis/draft 52a6c452） |
| 文件 | 3404（3399 html + 5） | **3527**（3524 html = 3523 section + index；3 资产 14882.css / icon-dark.png / icon-light.png） |
| 大小 | 187,989,141 B | **182,305,884 B** |
| index section 链接 | 3157 | **3523** |
| 条款集合差异 | — | **+422 / -56**（delta tsv 478 数据行 + 表头 = 479 行） |

### 新增族（可读清单，按族内条数排序，完整清单见 evidence/iso-draft-delta-2026-12-02.tsv）

| 族 | 新增条数 | 主题 |
|---|---|---|
| mdspan.sub | 16 | C++26 mdspan submdspan |
| meta.reflection | 16 | C++26 反射（P2996） |
| simd.mask | 12 | C++26 std::simd |
| exec.get / exec.snd / exec.parschedrepl / exec.run / exec.scope / exec.set / exec.adapt / exec.opstate / exec.queryable | 各 11/6/5/5/5/3/3/3/3 | C++26 std::execution（P2300 系列） |
| mdspan.layout | 10 | mdspan layout mapping |
| ptrtag.pair | 9 | 指针标签 |
| cpp.embed / cpp.embed 族 | 8 | #embed（C++26） |
| inplace.vector | 8 | C++26 inplace_vector |
| optional.ref | 8 | C++26 optional<T&> |
| expr.const | 7 | 常量求值修订 |
| basic.contract / dcl.contract / support.contract | 5 / 3 / 4 | **C++26 contracts**（旧树完全没有） |
| diff.cpp23 / diff.cpp26 | 5 / 4 | 版本差异说明 |
| range.cache / range.as / range.concat | 5 / 4 / 4 | C++26 ranges |
| simd.permute / simd.expos / simd.flags | 4 / 3 / 3 | std::simd |
| stopsource.inplace / stoptoken.inplace / stopcallback.inplace | 4 / 3 / 3 | C++26 stop_token |
| alg.rand | 3 | C++26 随机算法 |
| bit.permute / bit.shift | — | C++26 位操作 |
| fs.path / mdspan.accessor / thread.attributes / dcl.attr | 各 2–4 | 杂项 |

**删除的 56 条**：`depr.*` 族（弃用条款整批，21 条）、`mdspan.submdspan*` 族（8 条，改名为 mdspan.sub）、
`diff.header.*`、`type.index.*`、`stoptoken.*`、部分 `diff.cpp23.*` —— 均为改名/重组或合并到新节
（例如 `expr.ass` → `expr.assign`、`over.ass` → `over.assign`）。

### 下载方式（实测）

- 源是 eel.is 的扁平站点；页面链接为**无扩展名相对链接**（`href='temp.decls#temp.alias'`）。
- 镜像脚本（python3，标准库，零依赖，8 线程，共 955.2s / 3523+3 页；下载后把 `href='X#frag'` 改写为
  `href='X.html#frag'`、`./` → `index.html`，与旧树 WithExtension 形态一致；按字节读取未做二次编码）：
  `/home/nick/workspace/_eel_mirror/mirror.py <outdir> 8`（脚本副本在 evidence/）。
- 备选证据：`wget -r -l1 -E -k -np https://eel.is/c++draft/temp.alias` 单页实测也能改写为
  `temp.decls.html#temp.alias`（同形），只是逐页串行；curl 8 线程 100 页 21.4s / 8.87MB 的速率估算
  与实际（955s 全量）同量级。
- 未用/未碰：旧树 cxx-2024-01-12 内容未改，仍可对照。

### 校验（PM 要求 c：本地快照 vs 现拉）

1. `index.html` Generated 行 = `Generated on 2026-12-02`；
2. 随机 20 个 section（seed=20261216，从 3523 个链接里 random.sample）：
   本地字节 == 现拉 eel.is + 同一改写，**20/20 identical**；
3. 10 个支撑结论的 section + index：本地 sha256 == 现拉改写 sha256，**11/11 equal**
   （`evidence/iso-local-vs-live.tsv`，含 sha256 前 16 位）。

## 二、cppreference（官方发布 v20250209）

| 项 | 旧 `/mnt/sda3/diabloforum/cpp-2024-07-07/` | 新 `/mnt/sda3/diabloforum/cpp-20250209/` |
|---|---|---|
| 来源 | 2024-07 快照 | `github.com/PeterFeicht/cppreference-doc/releases/download/v20250209/html-book-20250209.tar.xz`（6,650,380 B） |
| 文件 | 6769（en 6653：c 618 / cpp 6031；common 116） | **6756**（en 6640：c 626 / cpp 6010；common 114）+ 2 tag xml |
| 大小 | — | 355,410,140 B |
| Cached 页脚 | `Cached 20240707222211` 等 | **`Cached 20250205011502`** 等 |
| 布局 | en/ + common/ 在根 | 解包后 `reference/en`、`reference/common` 已在根上移（`mv reference/en reference/common .`） |

### 旧新 3 页对照（PM 要求 e）

| 页 | 旧字节 (Cached) | 新字节 (Cached) |
|---|---|---|
| en/cpp/language/template_parameters.html | 151,435 (`Cached 20240707222211`) | 153,870 (`Cached 20250205011502`) |
| en/cpp/language/constexpr.html | 80,304 (`Cached 20240619163354`) | 88,212 (`Cached 20250205011438`) |
| en/cpp/language/constraints.html | 98,897 (`Cached 20240619163353`) | 110,619 (`Cached 20250205011437`) |

- 未用 cppreference-doc 的 `source` 目标（会压站点，PM 明确否掉）。
- 边界：仓库 2025-12-08 有 `v20251201` tag（commit 4f773b792f "Release v20251201"），但 GitHub **没有**
  挂该 release 资产（`html-book-20251201.tar.xz/.zip` 实测 404，Archives 页仍只列 20250209）→
  官方可下载最新就是 20250209。

## 三、报告引用 ISO 链接（KPI 第 3 条，10 条已核）

| case | 条款 | eel.is 链接（现 curl 200，锚点 id 在页中） | 本地=现拉 |
|---|---|---|---|
| PR102624 | [temp.inst]/5 | https://eel.is/c++draft/temp.inst#5 | ✓ |
| PR102624 | [expr.prim.lambda.closure]/1 | https://eel.is/c++draft/expr.prim.lambda.closure#1 | ✓ |
| PR102624 | [dcl.fct]/1 | https://eel.is/c++draft/dcl.fct#1 | ✓ |
| PR99505 | [dcl.type.decltype]/1 | https://eel.is/c++draft/dcl.type.decltype#1 | ✓ |
| PR99505 | [expr.context]/1 | https://eel.is/c++draft/expr.context#1 | ✓ |
| PR102728 | [expr.prim.req]/1 | https://eel.is/c++draft/expr.prim.req#general-1 | ✓ |
| PR102728 | [expr.prim.req.compound]/1 | https://eel.is/c++draft/expr.prim.req.compound#1 | ✓ |
| lambda CWG2794 | [temp.alias]/5 | https://eel.is/c++draft/temp.alias#5 | ✓ |
| GCC P3424R2 候选 | [basic.stc.dynamic.deallocation]/3 | https://eel.is/c++draft/basic.stc.dynamic.deallocation#3 | ✓ |
| clang P2686R5 | [dcl.struct.bind]/1 | https://eel.is/c++draft/dcl.struct.bind#1 | ✓ |

（明细与脚本输出：`evidence/eel-anchor-check.tsv`。全部 curl_rc=200、id_in_live=True、local_equals_live=True。）

**新快照带来的一处条文变化（实测）**：`[basic.stc.dynamic.deallocation]/3` 新文含
“A deallocation function shall not have a potentially throwing exception specification ([except.spec]).”
—— 旧 2024-01-12 快照里该段只写 “If a deallocation function terminates by throwing an exception, the behavior is undefined.”
（在 /4）。这正对应 P3424R2 入选新草案（12-17 的 GCC P3424R2 候选标准依据可用新条文了）。

## 四、可复算命令

```bash
ls /mnt/sda3/diabloforum/cxx-2026-12-02/*.html | wc -l      # 3524
ls /mnt/sda3/diabloforum/cxx-2026-12-02 | wc -l             # 3527
grep -o 'Generated on [0-9-]*' /mnt/sda3/diabloforum/cxx-2026-12-02/index.html   # 2026-12-02
find /mnt/sda3/diabloforum/cpp-20250209 -type f | wc -l    # 6756
grep -m1 Cached /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/template_parameters.html   # 20250205011502
wc -l /mnt/sda3/diabloforum/cxx-2026-12-02.delta.tsv         # 479
awk -F'\t' '$1=="added"' /mnt/sda3/diabloforum/cxx-2026-12-02.delta.tsv | wc -l   # 422
```

## 五、其它 KPI 本轮同批实测（附）

### 上游提交监控（KPI 第 5 条，2026-12-16 09:0x 现查）
- GCC #102624 comments = 4（末条 2026-12-08T23:13:22Z，是我自己的评论 1908 字符）→ 无 maintainer 新回复
- GCC #128612 comments = 2（末条 2026-12-09T01:40:10Z，我自己的 1843 字符）→ 无新回复
- LLVM #139387 comments = 3（末条 2026-12-08T22:23:52Z，nickhuang99 我自己的）→ 无新回复
- LLVM #123414 comments = 4（末条 2026-12-09T02:05:35Z，zygoloid）→ 我上轮已回（12-08 的 comment）
→ 四条均无新 maintainer 回复，无需响应。

### 新 bug 量化（KPI 第 4 条）本轮状态
- 12-16 新发现 bug = **0**（按口径不编；本条不扩容见 12-17 的候选，勿混算）
- 既有 open bug 复核 ≥3 条：见我名下 GCC open 11 条（102235/102410/102624/102721/102728/102735/104091/104113/104255/104358/119880）
  与 LLVM open 6 条（98185/97779/77027/53479/51253/51242）的官方 status 本轮现 curl（上面 reporter= 那条命令）。
