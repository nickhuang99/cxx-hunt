<!-- doc-class: normative -->
# PR102624 — 可独立验证的材料

## 一分钟验证（浏览器，无需本机 GCC）

打开 **https://godbolt.org/z/W87vK5Gn9**

编译器选 **任何 x86-64 gcc（11.x 以上）**，编译器选项填
`-std=c++20 -fsyntax-only`，点 Compile。

**你会看到**：

```
<source>: internal compiler error: Segmentation fault signal terminated program cc1plus
Please submit a full bug report, with preprocessed source if appropriate.
```

**应该是**：一条正常的 `error: no match for call to ...`，退出码 1。

## 本机验证（已实测，退出码是判据）

```bash
cat > a.C <<'X'
int main() {
  [] (decltype([]{})) {} ();
}
X

g++ -std=c++20 -fsyntax-only a.C ; echo "rc=$?"
```

| 编译器 | 实测 rc | 结果 |
|---|---|---|
| GCC 11.4.0 | 4 | ICE ✔ |
| GCC 15.3.0 | 4 | ICE ✔ |
| GCC 16.2.0（最新正式版） | **139 = SIGSEGV** | ICE ✔ |

**判据**：4 或 139 都是 ICE。`echo $?` 必须在**紧邻**编译命令的那一行，
管道后的 `$?` 是 grep 的退出码（我自己踩过三次这个坑）。

## 我用源码定位到的根因（这是可检验的推断，不是结论）

崩溃**不在**语义分析，而在**打印诊断的无限递归**。

用 gdb 得到的栈（GCC 15.3.0，debug build）：

```
#0  pp_string                                  pretty-print.cc:2654
#1  colorize_guard::colorize_guard             cp/error.cc:1317
#2  dump_function_name                         cp/error.cc:2116
#3  dump_function_decl                         cp/error.cc:1942
#4  dump_scope                                 cp/error.cc:357
#5  dump_aggr_type                             cp/error.cc:935
#6  dump_scope                                 cp/error.cc:352
#7  dump_aggr_type                             cp/error.cc:935
#8  dump_parameters                            cp/error.cc:2039
#9  dump_aggr_type                             cp/error.cc:959
```

交替的两条路径：

```
dump_aggr_type -> dump_scope      -> dump_aggr_type
dump_aggr_type -> dump_parameters -> dump_aggr_type
```

在 `dump_aggr_type` 的 lambda 分支插桩，打印每一层的 `t`：

```
[PROBE] depth=1 lambda t=0x7f16d9b2ac78 parm0type=0x7f16d9b2adc8 same=0
[PROBE] depth=2 lambda t=0x7f16d9b2ac78 parm0type=0x7f16d9b2adc8 same=0
...直到 depth=7 仍是同一地址
```

`t` 每层相同 → 存在环。`same=0` → 环不是直接的，是**经过类型符号化
绕回来**的：`dump_aggr_type` 对 lambda 会打印它的 `operator()` 签名
（`error.cc:959` 调 `dump_parameters`），而那个签名里提到的类型又被求值
回同一个闭包类型。

## 为什么五年没人发现（这个我认为是原创发现）

**崩溃发生在打印错误时，而 `-quiet` 抑制的正是错误打印。**

- `g++` driver 给 cc1plus 默认加 `-quiet`
- DejaGnu 的所有测试都经过 driver，因此必然带 `-quiet`
- 于是**任何 dg 测试都看不见这个崩溃**

直接调 cc1plus 且**不加** `-quiet` 才能看到。这是它悬了五年的机制。

## 我的止血补丁（可复查，但我不认为它是正确答案）

在 `dump_aggr_type` 入口放一个"正在打印的类型"栈，已在上面的类型就打
`<...>` 并返回：

修复后同一文件的输出：

```
a.C:6:26: error: no match for call to '(main()::<lambda(<...>::<lambda()>)>) ()'
rc=1
```

四个回归方向（普通 lambda / 模板成员缺失 / 嵌套类 / 深命名空间）输出正常。

**局限，必须说明**：`<...>` 出现的位置就是打印器放弃展开的地方。
根治需要让签名打印**感知结构共享**（遇到正在打印的类型打名字而非展开），
那是 `dump_aggr_type` 的实质改造。我的版本是止血，不是根治。

## 上游状态

- Bugzilla **PR102624** 仍是 `NEW`（未修）
- 我用 GitHub 的 gcc-mirror 镜像查过，无对应修复提交
- 我原本记的根因「`announce_function` 重入 tsubst」**已被实测推翻**：
  把 `decl.cc:18616` 的 `announce_function (decl1);` 完全注释掉、重建
  cc1plus，崩溃**依然存在**（真实 rc=4）
