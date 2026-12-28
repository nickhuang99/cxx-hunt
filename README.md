# cxx-hunt — C++ 编译器缺陷猎取

> 本项目由 [gopi](https://github.com/nickhuang99/gopi) 开发 —— 单文件 Go 二进制 coding agent：任务记为账本一行，worker 在自己的 clone 里跑完并自合并，经验入记忆。


本仓库是我的工作产物：发现的缺陷、判定方法、比对工具、最小复现用例。
**不含**任何第三方代码或产物。

## 这里没有的东西（故意的）

| 不放 | 为什么 |
|---|---|
| GCC / clang 源码树与构建产物 | 别人的代码，且是 8GB blob |
| 上游 Bugzilla 报告的原始 JSON | 别人写的 bug 报告，只引用编号 |
| 变异用例的 630 个生成文件 | 可再生的产物；仓库存的是**生成器** |

## 目录

```
findings/   我写下的判定报告（每份都区分「实测」与「推断」）
reports/    可直接粘贴上游的英文缺陷报告正文 + 中文摘要 + 提交通道真实状态
cases/      最小复现用例；每个都能独立编译
tools/      比对与生成脚本
devdoc/     方法与流程
```

## 怎么跑

编译器在仓库**之外**（这是本机的环境，不是项目的一部分）：

```
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
G16=/mnt/sda1/gccdev/install/bin/g++
CC1=/mnt/sda1/gccdev/install/libexec/gcc/x86_64-pc-linux-gnu/16.2.0/cc1plus
G11=/usr/bin/g++
CLANG=/usr/local/bin/clang++
```

判定方法见 findings/cxx-bug-hunting-sop.md。两条最容易踩的假阳性：

1. **cc1plus 直调不继承 driver 的 `-I`** → 会假报 `type_traits: 没有那个文件或目录`，
   看着像差异，其实是用例没编译到。
2. **退出码不能经管道取** → `cmd | head; echo $?` 拿到的是 `head` 的退出码。

## 当前状态

已确认 7 个 GCC PR 的修复状态（3 修 4 未修），其中 p99505 与 p102624 在
GCC 16.2.0 上仍段错误。详见 findings/。

## findings 索引

| 文档 | 内容 | 关键结论 |
|---|---|---|
| [clang13-crash.md](findings/clang13-crash.md) | clang 前端崩溃 | **clang 13–16 段错误，17.0.1 已修复**；GCC 自始干净拒绝 |
| [gcc-pr-verification.md](findings/gcc-pr-verification.md) | 7 个 PR 的修复判定 | 101402/104091/104113/104358 已修；**102624/99505/102728/104255 未修** |
| [pr102624-trunk-verdict.md](findings/pr102624-trunk-verdict.md) | **master 17.0.0 trunk 第一手判定（已修正用错用例）** | 仍未修，机制是 rc=4 ICE / `-quiet` 可遮蔽；初版误用 p99505 用例报 rc=139 已更正 |
| [gcc-hunt-exhaustive.md](findings/gcc-hunt-exhaustive.md) | 735 变异用例边界穷尽 | 102624 的 `-quiet` 遮蔽机制（原创发现） |
| [gcc-40bugs-verdict.md](findings/gcc-40bugs-verdict.md) | 40 个 Bugzilla 条目真实状态 | 25 已结案，**15 未结**（10 NEW / 3 UNCONFIRMED / 2 SUSPENDED） |
| [gcc16.2.0-build-report.md](findings/gcc16.2.0-build-report.md) | GCC 16.2.0 源码构建 | gcc.sum **42178 PASS / 0 FAIL**；g++.sum **162837 PASS / 0 FAIL** |
| [p102728-verdict.md](findings/p102728-verdict.md) | requires 中 lambda 被误拒 | **rejects-valid**，四轴 × 三编译器矩阵 |
| [p99505-root-cause.md](findings/p99505-root-cause.md) | 诊断路径栈溢出 | gcc11 rc=4、gcc16 rc=139，四通道全崩 |
| [cxx-bug-hunting-sop.md](findings/cxx-bug-hunting-sop.md) | 判定方法论 | 七关 + 两条假阳性陷阱 |
| [compiler-inventory.md](findings/compiler-inventory.md) | 本机编译器盘点 | GCC 7.5/9.5/11.4/12.3/16.2 + Clang 12/13 + 自建 14-17 |
| [llvm-issue-body.md](findings/llvm-issue-body.md) | LLVM issue 正文 | 待提交 |
| [lambda-closure-type-alias.md](findings/lambda-closure-type-alias.md) | lambda 闭包类型起别名 | **C++20 起可行**；`using L=decltype([]{...})` 后可特化。模板别名+函数模板特化 clang 13-20 全拒、GCC 全收 |
| [same-instance-lambda-matrix.md](findings/same-instance-lambda-matrix.md) | 13 编译器 × 12 用例矩阵 | **clang 7 个版本全判「同实例两次不同」、GCC 全判相同**；GCC 11/14.4/15.3/16.2 |
| [clang22-check-clang-verdict.md](findings/clang22-check-clang-verdict.md) | clang-22.1.8 全量 check-clang | **54 个失败全部源于本机 gcc-12/g++-12 不配对**，非 clang 缺陷 |
| [clang-14-15-16-check-clang.md](findings/clang-14-15-16-check-clang.md) | clang 14.0.6/15.0.7/16.0.6 全量 check-clang | **三版本 Failed 全为 0**（Total 29883/31079/33262），故「逐条归类 FAIL」无对象 |
| [clang-20-21-23-check-clang.md](findings/clang-20-21-23-check-clang.md) | clang 23.1.7/21.1.8/20.1.8 的 check-clang（含 20/21 阻断） | 23.1.7 只跑完 Preprocessor 子目录 **388 / 373 / 3 Failed**（3 个均为本机环境）；20.1.8、21.1.8 **零用例**，两者都有实测阻断证据非"没时间" |

## 验证方法：godbolt API

不装多版本编译器也能拿到版本边界（无需 key）：

```bash
curl -s -X POST "https://godbolt.org/api/compiler/clang1600/compile" \
  -H "Content-Type: application/json" -H "Accept: application/json" \
  -d '{"source":"int main(){}","options":{"userArguments":"-std=c++20","filters":{"execute":false}},"lang":"c++"}'
```

`GET https://godbolt.org/api/compilers/c++` 列出全部编译器 id。
返回 JSON 的 `code` 字段即退出码（139 = SIGSEGV 崩溃），`stderr[].text` 是诊断原文。

## cppreference 例子索引

与 C++ 标准/cppreference 相关的例子与核对记录见本仓 `findings/`：

- [`findings/cppref-261-scan-2026-12-12.md`](findings/cppref-261-scan-2026-12-12.md) — cppreference 扫描与核对记录
- [`findings/iso-draft-and-cppreference-update-2026-12-16.md`](findings/iso-draft-and-cppreference-update-2026-12-16.md) — ISO 草案与 cppreference 更新核对

新增例子直接放进 `findings/`，本索引是固定入口，gopi 主页不必随之改动。
