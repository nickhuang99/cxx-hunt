<!-- doc-class: normative -->
# 本机 C++ 编译器家底（唯一登记处）

**核对日期**：2026-12-07
**判据**：每个编译器都**真编一个 `int main(){}` 并运行**，不是只看 `--version`

脚本：`tools/compilers.sh`（`source` 后调 `cc_matrix <file.C>`）

---

## 一、GCC —— 4 个版本可用

| 版本 | 路径 | 来源 |
|---|---|---|
| **11.4.0** | `/usr/bin/g++-11` | 系统自带 |
| **14.4.0** | `/mnt/sda1/gccdev/gccs-install/14.4.0/bin/g++` | 源码构建 |
| **15.3.0** | `/mnt/sda1/gccdev/gccs-install/15.3.0/bin/g++` | 源码构建 |
| **16.2.0** | `/mnt/sda1/gccdev/install/bin/g++` | 源码构建（最新正式版） |

系统另有**不完整的** `gcc-7`(7.5.0) / `gcc-9`(9.5.0) / `gcc-12`(12.3.0)——
它们只有 C 编译器，**没有对应的 `g++`**，故不列入 C++ 矩阵。

### 套件验证状态

| 版本 | DejaGnu | 结论 |
|---|---|---|
| 16.2.0 | gcc.sum 42178 PASS / 0 FAIL，g++.sum 162837 PASS / 0 FAIL | ⚠️ **构建目录已删，数字无法复验** |
| 15.3.0 | 173196 PASS / 86 FAIL，413m38s | 85 个是 `guality` 一类（`-O0`/`-O1` 全 0 FAIL），非回归 |
| 14.4.0 | **未跑** | — |

---

## 二、clang —— 10 个版本可用

| 版本 | 路径 | 来源 |
|---|---|---|
| 13.0.1 | `.../install/clang-13/bin/clang++` | 源码构建 |
| 14.0.6 | `.../install/clang-14.0.6/bin/clang++` | 源码构建 |
| 15.0.7 | `.../install/clang-15.0.7/bin/clang++` | 源码构建 |
| 16.0.6 | `.../install/clang-16.0.6/bin/clang++` | 源码构建 |
| 17.0.6 | `.../install/clang-17.0.6/bin/clang++` | 源码构建 |
| 20.1.8 | `.../clang-20.1.8-bin/LLVM-20.1.8-Linux-X64/bin/clang++` | **LLVM 官方二进制** |
| 21.1.8 | `.../clang-21.1.8-bin/LLVM-21.1.8-Linux-X64/bin/clang++` | **LLVM 官方二进制** |
| 22.1.8 | `.../clang-22.1.8-bin/LLVM-22.1.8-Linux-X64/bin/clang++` | **LLVM 官方二进制** |
| 23.1.7 | `.../clang-23.1.7-bin/LLVM-23.1.7-Linux-X64/bin/clang++` | **LLVM 官方二进制** |
| 23.1.7-assert | `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23` | **源码构建 + `LLVM_ENABLE_ASSERTIONS=ON`** |

（20-23 无 Linux 预编译包的说法是**错的**——LLVM 官方确实提供
`LLVM-<ver>-Linux-X64.tar.xz`，此前判断有误。）

### check-clang 验证状态

| 版本 | Passed | Failed | 备注 |
|---|---|---|---|
| 17.0.6 | **31018** | **0** | 需 `LD_LIBRARY_PATH` 指向 GCC16.2 lib64 |
| 16.0.6 | 30316 | 0 | |
| 14/15 | 已跑 | 见对应报告 | |

---

## 三、**必须的设置（不设则 clang 全部链不上）**

```bash
export CC_LIB="-L/usr/lib/gcc/x86_64-linux-gnu/11"
export CC_INC="-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11"
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/clangdev/install/clang-17.0.6/lib
```

### 三个已踩的坑（每个都会产生假象）

1. **不加 `-L/usr/lib/gcc/x86_64-linux-gnu/11` → `cannot find -lstdc++`**
   而 `-fsyntax-only` **看起来是通过的**——它从不链接。
2. **`rc=$?` 在管道后取的是 `grep` 的退出码**，不是编译器的。
   判据必须是**编译 + 运行 + 看运行退出码**。
3. **clang 自推导 GCC 安装目录会失败**，`<type_traits>` 报
   `file not found`。头文件必须用 `-isystem` 显式给出。

---

## 四、磁盘占用

| 目录 | 大小 |
|---|---|
| `/mnt/sda1/gccdev/install` (GCC 16.2.0) | 2.0 G |
| `/mnt/sda1/gccdev/gccs-install` (14.4 + 15.3) | 3.1 G |
| `/mnt/sda1/gccdev/gccs-build` (构建产物) | 7.9 G |
| `/mnt/sda1/gccdev/clangdev/install` | **53 G** |
| `/mnt/sda1/gccdev/clangdev/build` | 25 G |
| `/mnt/sda1/gccdev/clangdev/src` | 9.2 G |

分区：`/mnt/sda1` 237G 用 123G 剩 **102G**；`/mnt/sda2` 326G 用 15G 剩 **296G**；
`/` 183G 用 55G 剩 119G。

---

## 五、自检命令

```bash
cd /home/nick/work/cxx-hunt && source tools/compilers.sh
echo 'int main(){return 0;}' > /tmp/v.C && cc_matrix /tmp/v.C
```

**期望**：14 行全部 `OK  0`。
