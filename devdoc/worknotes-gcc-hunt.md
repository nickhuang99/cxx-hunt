<!-- doc-class: historical -->
# 工作笔记：GCC 缺陷研究的过程经验（本地 notes）

会话：84e3daea-34bc-4246-bcb0-53e691978864
起笔：2026-12-08
用途：**过程性经验**——"怎么做的、踩了什么坑、为什么这样判断"。
     与 `findings/`（对外结论报告）不同，与 memory（检索库）不同，
     这份是给人读的、按时间推进的工作日志，经验不因 compaction 丢失。

---

## 笔记 1 — 源码工作流必须走官方 git，不能用 tar 包（2026-12-08，A2）

### 背景：我错在哪
我此前把修补丁打在 `/mnt/sda1/gccdev/gccs/gcc-15.3.0/gcc/cp/error.cc`，
那是 **tar.xz 解包目录，没有 .git**。后果：
- 无法 `git diff` / `git format-patch` / `git bisect`
- 无法对照上游最新代码
- 操作员批评的原话要点："你要修改代码一定要是最新的，否则怎么可能和旧版产生 diff"

### 怎么修的（一步步）
```bash
cd /mnt/sda1/gccdev/src-git/gcc          # 真 clone，gcc-mirror 全历史
# 症状：git ls-files | wc -l → 0（索引空），165772 个 HEAD 文件只有 6216 在磁盘
git read-tree HEAD                        # 重建索引，约 90s
git checkout -- .                         # 补齐 165772 文件，约 20s，~2-3GB
git status --porcelain | wc -l            # → 0，干净
git rev-parse --short HEAD                # d368af68aa3
cat gcc/BASE-VER                          # 17.0.0
```
成因：clone 用了 `--filter=blob:none`（partial clone），只取少量工作树文件，索引从未建立。

### 经验要点（可复用）
- **partial clone 的坑**：`blob:none` clone 后 `git ls-files` 可能是 0，
  `git status` 会把 16 万个文件误报成 D。修法是 `read-tree HEAD` + `checkout -- .`，
  不是重新 clone。
- **改代码前先确认三件事**：①有没有 `.git` ②`git ls-files` 是否非空
  ③`git status` 是否干净。三个都过了才动手。
- **master 是 17.0.0 experimental**（DATESTAMP 20261206），不是 16.2 正式版；
  在 trunk 上改才能和上游产生有意义的 diff。
- 15.3.0 tar 目录此后只当"旧版对照"，不再往里改代码。

---

## 笔记 2 — 在 master 上从零构建 cc1plus 的正确顺序（2026-12-08，A3）

### 背景：直接 `make -C gcc cc1plus` 会连崩两次
缺 libiberty/libcpp 等宿主工具链库。报错是链接阶段的 undefined reference，
容易被误判成源码问题。

### 正确顺序（实测成功，21.75 分钟）
```bash
cd /mnt/sda1/gccdev
mkdir gcc17-build && cd gcc17-build
../src-git/gcc/configure --prefix=/mnt/sda1/gccdev/gcc17-install \
  --disable-bootstrap --enable-languages=c++ --disable-multilib --disable-werror
make configure-gcc       # 先生成各子目录 Makefile
make -j4 all-build       # 宿主工具链：libiberty / libcpp / libdecnumber
make -j4 all-gcc         # 最后才 gcc 本身
# 结果 gcc/cc1plus 600293488 字节，-fself-test 7715550 pass
```
关键：srcdir 必须指向**含 MAINTAINERS 的仓库根** `/mnt/sda1/gccdev/src-git/gcc`，
不是 `src-git/gcc/gcc` 子目录（那是 gcc 语言前端子项目，缺顶层文件）。

### 经验要点
- 构建 GCC 有严格依赖顺序：configure → all-build（宿主库）→ all-gcc（编译器本体）。
  跳步会在链接期炸，看起来像源码错，其实是前置库没编。
- `--disable-bootstrap` 省一半时间（用系统 gcc 编译，不用 gcc 编译自己三遍）；
  做 trunk 复现判定够用，做 release 才需要 bootstrap。
- `-fself-test` 的几百万 pass 是编译器自检，构建日志里出现即证明二进制健康。

---

## 笔记 3 — PR102624 在 17.0.0 trunk 仍未修：判定方法与坑（2026-12-08，A3）

### 判定方法（三通道交叉验证，不能只测一个）
复现用例：`int main() { [] (decltype([]{})) {} (); }`（`findings/verify-me/a.C`）
```bash
./gcc/xgcc -B./gcc/ -std=c++20 -fsyntax-only a.C          # driver 通道 → rc=139
./gcc/cc1plus -std=c++20 -fsyntax-only a.C                # 直调 → rc=139
./gcc/cc1plus -quiet -std=c++20 -fsyntax-only a.C         # 加 -quiet → 仍 rc=139
```
三通道**全部 rc=139**，才是"trunk 未修"的硬结论。只测一个可能被表象误导。

### gdb 栈的证据读法
`gdb -q -batch -ex 'run ...' -ex 'bt 24' --args ./gcc/cc1plus ...`
```
#9  dump_aggr_type(t=0x7ffff7743e70, flags=1) error.cc:1010
#10 dump_scope error.cc:379
#11 dump_aggr_type(flags=0) error.cc:986
#12 dump_parameters(parmtypes=0x7ffff7760348) tree.h:4072
#13 dump_aggr_type(t=0x7ffff7743e70, flags=1) error.cc:1010   ← 与 #9 完全相同
```
**读栈的关键**：看**重复帧的地址**。`#9` 与 `#13` 的 `t` 和 `flags` 逐字节相同，
`parmtypes` 也相同 → 4 帧一循环、永不收敛 = 无限递归的铁证。
如果只看函数名不看地址，可能把"深层但有限"误判成"无限"。

### 坑：崩溃在 pretty-print 而非语义分析
栈顶是 `colorize_start`（diagnostics/color.h:62），说明崩在**生成诊断文本最后一刻**。
所以 `-quiet`（关颜色）也照样崩——它只关着色，不关 pretty-print 本身。
推论：**这类崩溃无法用 `-quiet` 规避**，DejaGnu 遮蔽机制与我早先"加 -quiet 就通过"的
观察矛盾，需要重新核对（早先那个可能是 15.3.0 未优化构建 vs trunk 的差异，待查）。

### 坑：master 上没有我的补丁
`grep aggr_printing_guard cp/error.cc` 命中 0；HEAD blob=c2c56b8f。
我那个 56 行守卫**只存在于 15.3.0 tar 副本，从未进 trunk**。
所以在 trunk 上测的是纯净上游代码，结论可以作为"上游现状"直接引用。

### 为什么不 bisect
bisect 是找**引入 bug 或修复 bug 的 commit**。crash 仍在、没有修复点，bisect 无目标。
正确动作是把"trunk 仍崩"写进上游报告材料，走 gcc-patches 邮件列表流程。

---

## 笔记 4 — 用错用例导致的误判：两个 bug 张冠李戴（2026-12-08，A3 修正）

### 错误经过（一步步）
1. 初版 A3 我用 `findings/verify-me/a.C`（`int main(){ [] (decltype([]{})) {} (); }`）
   在 trunk 上测出三通道 rc=139 + gdb 4 帧递归栈，写成"PR102624 三通道 rc=139 无限递归"。
2. operator 说"一步一步做、写笔记"，我复核笔记"待续"里记的疑点：
   早先 `p99505-root-cause.md` §4.2 明写 PR102624 是 `cc1plus 4 / -quiet 0 / driver 0`，
   与我的"三通道 139"完全相反 —— 矛盾。
3. 查 `md5sum`：a.C=`4df699fa`，`cases/orig/p102624.C`=`e22a148c`，**两个不同的用例**。
   - a.C 是 `[] (decltype([]{})) {} ()` → 对应 **p99505**（栈溢出，不可遮蔽）
   - p102624.C 是 `template<class T> void spam(decltype([]{}) (*s)[sizeof(T)]=nullptr)` → **PR102624**（可遮蔽）
4. 用正确用例重测（trunk 17.0.0 + 16.2.0 双版本）：

| 通道 | PR102624 正确用例 | p99505（a.C） |
|---|---|---|
| driver（默认 -quiet） | **0**（静默） | 139 |
| cc1plus 无 -quiet | **4**（ICE） | 139 |
| cc1plus -quiet | **0** | 139 |

5. 结论修正：PR102624 **仍未修**——但机制是 rc=4 ICE、`-quiet` 可遮蔽，
   不是"无限递归"。真正未修的是老机制；4 帧递归栈属于 p99505。

### 教训（写下来，避免再犯）
- **复现用例是判定对象的身份**。同名目录下多个用例时，必须核对用例内容与该 bug
  的原始报告逐字一致，不能凭"都是 lambda+decltype"就当成同一个。
- **交叉验证发现矛盾时，优先怀疑自己的用例/环境，而不是急着改结论**。
  这次是 memory 里早先的对照表（p99505 §4.2）救了我 —— 它也证明"经验写下来"
  有价值：如果那份表没落盘，我会一直用错结论。
- **两个 bug 有同一个诱因元素（`decltype([]{})` 产生闭包类型参数）但不同崩溃路径**：
  诱因同族 ≠ 根因同源。分类时要看 rc、quiet 敏感度、栈深、崩溃函数四个维度，
  不能只看"都是 lambda"。
- **`md5sum` 是核对"是不是同一个用例"的最快手段**，比肉眼看代码可靠。

### 这一步正好印证 operator 的指令
"经验是宝贵的，不仅仅是 memory，还有你自己本地写下 notes" ——
如果没有早先落盘的 `p99505-root-cause.md` §4.2 对照表，这次张冠李戴不会被发现；
memory 里那条 #492（A3 判定）反而是**错的**（写进了 rc=139），需要更正（见下）。
**外部报告 + 本地笔记 + memory 三者要一致；不一致时以实测为准，并同时修正三处。**

---

## 待续（下一篇笔记）
- B 类测试套件缺口推进时，记录每个套件跑法与环境性失败的判别经验
