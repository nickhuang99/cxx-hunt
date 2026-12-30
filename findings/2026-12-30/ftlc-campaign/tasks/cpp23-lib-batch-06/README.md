# cpp23-lib-batch-06 — FTLC C++23 ranges 库特性三方实测（20 条）

清单：`../cpp23-lib-batch-06.features.txt`（20 条，源自 cppreference since-cxx23 抓取的 ranges 相关成员/特性）。
汇总：`batch-result.tsv`（无表头，20 行 × 9 列：`feature_id feature paper gcc_cc clang_cc ftlc_cc run_same verdict note`）。

## 布局
- `<feature>/case.cpp` —— 穿透性正面用例（-std=c++23 -O0，三方）
- `<feature>/cmd.txt` —— 完整复现命令
- `<feature>/result.txt` —— 三方 compile rc / run rc / stdout md5 / 错误首行 + FTM +
  探针说明（`-- extra probes`）
- `<feature>/verdict.md` —— 四态判定 + 依据
- DIFF 另带：`probe_*.cpp` 或 `min/repro_*.cpp`、`dedup-search.txt`、`issue-draft.md`
- `run3x.sh` —— 本批次三方对照脚本（`run3x.sh <feature-dir> <case.cpp-rel> <sandbox>`）

## 环境 / 口径
- ftlc 0.5.5 (x64-linux)（源码 HEAD 04df8fc49ed8）/ gcc (GCC) 16.2.0 / clang 23.1.7 ；Linux 5.15.0-185-generic
- 三方统一 `-std=c++23 -O0`；ftlc 一律 `FTLC_NOCACHE=1`；中间文件全在 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc16 需 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang23 用 gcc 16.2.0 libstdc++ 头（`-isystem .../include/c++/16.2.0` + arch + backward，`-L.../lib64 -lstdc++`）：
  `/usr/include/c++/11` 头（SANDBOX.md §4）缺所有 C++23 ranges 新增，`clang_c++11hdr=1` 仅作对照列记录，不算编译差异。
- FTM 探针：`ftlc/gcc/clang -std=c++23 -dM -E <(echo '#include <version>')`

## 判定汇总
- **支持 16**：01-from-range, 02-ranges-to, 04-iterator-sentinel-traits, 05-range-reference-traits,
  06-constant-range, 07-repeat-view, 08-as-rvalue-view, 10-as-const-view, 12-zip-view,
  13-zip-transform-view, 14-adjacent-view, 15-views-pairwise, 16-adjacent-transform-view,
  17-views-pairwise-transform, 19-slide-view, 20-chunk-by-view
  （三方 cc=0、run=0、stdout md5 逐字节相同；探针亦同）
- **DIFF 4**：
  - `03-elements-of` —— P1206R7：ftlc 不能命名 `std::ranges::elements_of<T>`（`use of undeclared identifier 'ranges'` /
    `expected a type`）；gcc=clang cc=0 run md5 89779b428a67fa0f336bf7689fb65808。**唯一缺口是名字**：
    `co_yield std::ranges::elements_of(r)` 在 `std::generator` 内 ftlc 三方一致可跑（`probe_generator_elements_of.cpp`），
    类型在 prelude 里叫 `__ranges_elements_of`（coroutine.hpp:330）→ `min/repro_elements_of_min.cpp` + `issue-draft.md`
  - `09-join-with-view` —— P2441R2：主用例三方一致；`ranges::view<decltype(vv|views::join_with(0))>` ftlc=0 vs gcc=clang=1
    → **known #803（open），不开新 issue**（证据 `min/repro_join_with_view_concept.cpp` + `dedup-search.txt`）
  - `11-enumerate-view` —— P2164R9：主用例三方一致；`enumerate_view` 套在 filter_view（非 sized forward）上
    `common_range` ftlc=1 vs gcc=clang=0（[range.enumerate.view] end() 应该返回 sentinel；prelude ranges.hpp:1128-1136 恒返 iterator）
    → 新草稿（同 bug 类 #833 未列 enumerate_view）`min/repro_enumerate_common_range.cpp`
  - `18-chunk-view` —— P2442R1：主用例三方一致；两处概念建模 diff：
    (a) chunk over filter（非 common forward 基）`common_range` ftlc=1 vs 0（[range.chunk.view.fwd] end() 应为 default_sentinel；
    ranges.hpp:1440-1446 恒返 __chunk_it）；(b) chunk over `std::list`（bidirectional）内层块 `sized_range` ftlc=1 vs 0
    （[range.chunk.fwd.iter] value_type = views::take(subrange(current_,end_),n_) 非 sized）
    → 新草稿（同 bug 类 #833 未列 chunk_view）`min/repro_chunk_*.cpp`
- **拒绝 0 / ftlc-unsupported 0 / not_run 0**
- **known #701（FTM 宏差异，不重报）**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202302L；
  `__cpp_lib_containers_ranges` ftlc UNDEF vs 202202L。其余 10 个 FTM 三方一致：
  to_container 202202L、repeat 202207L、as_rvalue 202207L、join_with 202202L、as_const 202311L、
  enumerate 202302L、zip 202110L、chunk 202202L、slide 202202L、chunk_by 202202L。
- 注：`gcc≠clang` 的场合（本批 case 未见）不算 ftlc DIFF；clang 用 /usr/include/c++/11 头失败（clang_c++11hdr=1）
  是旧头缺 C++23，仅作对照。
