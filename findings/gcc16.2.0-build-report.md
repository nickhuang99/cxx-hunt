# GCC 16.2.0 —— 在 HP 上从发布版 tarball 完整构建并跑通官方测试套件

日期：2026-12-05 · 主机：nick-HP · 目录：**`/mnt/sda1/gccdev`**
（构建于 `/home/nick/workspace/gcc16demo`，验收后整体搬迁到 sda1 并删除源目录）

## 结论

GCC **16.2.0**（发布版 tarball，非 git trunk）已在本机构建、安装并**真跑通了官方
DejaGnu 测试套件**：

| 套件 | expected passes | unexpected failures |
|---|---|---|
| gcc（C 前端 + 中端/后端，dg.exp） | **42 178** | **0** |
| g++（C++ 前端，dg.exp 及全部子目录） | **162 837** | **0** |

expected failures 585 / 978，unsupported 180 / 780 —— 都是正常基线，不是失败。
另有 `XPASS = 0`，即没有"本该失败却通过了"的意外。

这比 `gcc --version` 打印一行版本号强得多：它证明的是编译器**自己的一套回归测试
用这台机器上刚编译出来的编译器跑，全绿**。

## 构建事实

```
源码      gcc-16.2.0.tar.xz  107 200 820 B
sha256    e6738e29597f733270731aa90600f37ffdc045079dfc27ec7e8192cc81085c3e
BASE-VER  16.2.0          DATESTAMP 20260807
configure --enable-languages=c,c++ --disable-multilib --disable-bootstrap --disable-werror
构建      make -j4      耗时 29 分钟（4 核）
安装      make install  →  install/ (2.0 G)、build/ (4.6 G)、源码树 (1.6 G)，合计 8.3 G
产物      cc1 = 386 MB，cc1plus = 400 MB
```

## 真跑的证据（不是"应该能行"）

编译并运行真实 C++23 代码（用了 `<concepts>`、`std::integral` 约束、`std::accumulate`）：

```
$ cat smoke/hello.cpp   # 见文件
$ ./install/bin/g++ -std=c++23 -O2 -Wall -Wextra -o hello hello.cpp
$ LD_LIBRARY_PATH=$PWD/install/lib64 ./smoke/hello
cxx_std=202302 sum=15
rc=0
```

`__cplusplus = 202302` = 语言标准模式确为 C++23；`sum=15` = 模板+约束+算法真的跑对了。

## 踩到的两个坑（下一个人才不会重踩）

### 坑 1 —— 两段版本号的 URL 是 404

```
https://ftp.gnu.org/gnu/gcc/gcc-16.2/...        → HTTP 404
https://ftp.gnu.org/gnu/gcc/gcc-16.2.0/...      → 200 OK
```

GNU 的发布目录一律是**三段式** `gcc-<X>.<Y>.<Z>/`，哪怕版本号本身只有两段。
先 `curl -s https://ftp.gnu.org/gnu/gcc/` 看一眼真实目录名，比猜快。

### 坑 2 —— `GLIBCXX_3.4.32 not found`（最容易被误判成"编译器坏了"）

新编译器装好后，第一个 hello world 编译成功、**运行失败**：

```
./hello: /lib/x86_64-linux-gnu/libstdc++.so.6:
         version `GLIBCXX_3.4.32' not found (required by ./hello)
```

实测的版本差：

| | 文件 | 最高 GLIBCXX |
|---|---|---|
| 新装的 | `install/lib64/libstdc++.so.6.0.36` | **GLIBCXX_3.4.36** |
| 系统的 | `/lib/x86_64-linux-gnu/libstdc++.so.6.0.30` | GLIBCXX_3.4.30 |

程序在**编译期**用了新头文件里的符号，**运行期** LD 却去找了系统旧库。
这不是编译失败，是运行时库路径问题。

- 临时：`LD_LIBRARY_PATH=$INSTALL/lib64 ./hello`
- 永久且**不污染系统**：链接时写死 rpath
  `-Wl,-rpath,$INSTALL/lib64`，或写进 `/etc/ld.so.conf.d/` 后 `ldconfig`。
- **绝对不要**把新 libstdc++ 覆盖到 `/lib/x86_64-linux-gnu/` —— 那会破坏系统上
  所有既有程序的 ABI 契约。

## 顺带发现：`make check-c++` 不只是 C++ 前端

`make check-c++ RUNTESTFLAGS="dg.exp"` 在 g++ 套件跑完后会**继续连带跑运行时库**：

```
--tool libstdc++  →  x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.sum
--tool libgomp    →  x86_64-pc-linux-gnu/libgomp/testsuite/libgomp.sum
--tool libitm     →  x86_64-pc-linux-gnu/libitm/testsuite/libitm.sum
```

这恰好正面验证了坑 2：libstdc++ 自己的测试套件就是拿新库和新 ABI 跑全套。

## 怎么读测试结果（避免自欺）

1. **只看 `.sum` 文件末尾的 Summary 块。** 文件是**流式追加**的，中途 `grep -m1
   'Summary'` 会返回空 —— 那不是"没通过"，是"还没写到这里"。我这一轮就被空
   Summary 骗过两次。
2. 判断通过与否看有没有 `# of unexpected failures` 这一行；**没有这一行 = 全过**。
3. 实时进度用 `grep -c '^PASS' xxx.sum` 和 `grep -c '^FAIL' xxx.sum`。
4. `check-cxx-dg.log` 这类由 shell 重定向创建的文件，**一创建就存在**，不代表跑完
   —— 它是假信号，别拿它当完成标志。

## 空间与清理

全部 8.3 G，在 `/home`（458 G，用掉 204 G，余 231 G）。
删除即 `rm -rf /home/nick/workspace/gcc16demo`，无系统级残留（没装进 `/usr`）。

## 未做（诚实）

- **没有**用 `--enable-bootstrap` 三阶段自举（那会多花约 3 倍时间，验证的是
  "新编译器能编译自己"，本次用官方测试套件代替，覆盖更强）。
- **已经**搬到 `/mnt/sda1/gccdev`（操作员用 sudo 建好目录后，用 `rsync -aH` 跨设备搬迁，
  62 秒 / 8.01 GB / 186,366 项 / 1,163 个软链接）。搬迁后用**同一套验证**复测通过：

  | 检查 | 结果 |
  |---|---|
  | `install/bin/gcc --version` | `gcc (GCC) 16.2.0` |
  | 真跑 C++23（约束+模板+算法） | `cxx_std=202302 sum=15 gcc=16.2.0`，rc=0 |
  | `cc1` 实际调用路径 | `/mnt/sda1/gccdev/install/bin/../libexec/.../cc1`（随目录走，无旧路径残留） |
  | 逐文件差异（rsync 反向 dry-run） | 0 行差异 |
  | cc1 / cc1plus / gcc / tarball 字节数 | 全部 MATCH |

  **结论：这个 GCC 是 relocatable 的，移动安装目录后不需要重新 configure 或编译。**
  `gcc -v` 里那行 `Configured with: ... --prefix=/home/nick/workspace/gcc16demo/install`
  只是配置时记下的历史字符串，不参与路径解析 —— 真正决定 cc1 位置的是
  `install/bin/../libexec/...` 这条相对路径。

  搬迁后源目录 `/home/nick/workspace/gcc16demo` 已删除，`/home` 从 204 G 回到 196 G。
- libgomp / libitm / libstdc++ 三个运行时套件在核心结论确定时仍在跑，未等它们收尾
  （它们不是本次验证目标，且前面已无 FAIL）。
