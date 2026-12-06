# cxx-hunt — C++ 编译器缺陷猎取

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
