<!-- doc-class: normative -->
# godbolt-local — 本地编译器探索器（操作员 2026-12-15 新任务）

操作员原话要点：「godbolt.org 是最好的试金石……应该给这个 agent 下一个任务：做一个类似 godbolt 的网站，
不是在网上做，而是本地上能生成……把自己本地的 gcc/clang 编译器做一个下拉菜单，我把代码拷贝到网页里、
选择哪个编译器，直接一试就知道……还有一个：这个网页要把两个编译器能支持的部分放在上面——cppreference
的 compiler_support 和 clang 的 cxx_status——要让我们一个 tab 上就能查这个 feature 是否支持。」

## 一、状态：已运行

- **本机（nick-HP）**：`http://127.0.0.1:8123/`
- **局域网**：`http://192.168.1.5:8123/`
- 由 systemd user unit `godbolt-local.service` 托管（`systemctl --user status godbolt-local`）；
  二进制 `/tmp/godbolt-local`（构建自本目录 `main.go`，零依赖 stdlib）。
- 重启：`cd tools/godbolt-local && go build -buildvcs=false -o /tmp/godbolt-local . && systemctl --user restart godbolt-local`
  （assets 目录就是本目录的 `assets/`，systemd unit 的 WorkingDirectory 指向它）。

## 二、功能

单页 UI（`/`）：
1. **编译 / 运行** tab：C++ 代码 textarea + 编译器下拉（14 个）+ std 下拉 + 「运行」勾选框 + 编译/运行按钮。
   - POST `/run` {code, compiler, std, mode} → 返回 compile_rc / run_rc / output(诊断原文) / stdout / stderr / dur_ms。
   - 页面原样回显诊断，含 `internal compiler error: ...` 这类 ICE 原文（这就是操作员要的"试金石"）。
2. **官方支持矩阵查询** tab（也可用 `http://127.0.0.1:8123/#matrix` 直接打开）：
   - 搜索框按 P-number（如 P1814R0 / P1143R2）、feature 名（constinit / deducing this）或版本号过滤。
   - 表格 5 列：Paper / Feature / GCC / Clang(cppref) / Clang 官方。
   - 数据来自本地快照（`assets/`，从 `study/official-support-matrices/` 复制，不每次联网）：
     `cppreference-compiler-support.html`（515 条，GCC/Clang 列）+ `clang-cxx-status.html`
     （240 条，补充每条的官方 Clang 版本判定，如 `Clang 19 (Partial)`）。

## 三、编译器清单（14 个，下拉可见）

来自 `tools/compilers.sh` 的 GCC_LIST / CLANG_LIST，全部在磁盘上验证存在：
- GCC 11.4.0（系统）/ 14.4.0 / 15.3.0 / 16.2.0（源码构建）
- clang 13.0.1 / 14.0.6 / 15.0.7 / 16.0.6 / 17.0.6 / 20.1.8 / 21.1.8 / 22.1.8 / 23.1.7（源码构建，asserts ON）
- clang 13.0.1-assert（源码，asserts ON）

**注**：`compilers.sh` 的 CLANG_LIST 里 23.1.7 与 23.1.7-assert 指向同一路径（脚本自身的小 bug）；
这里改登记了真正不同的 `clang-13.0.1-asserts`（assertions ON 的独立构建），所以是 14 个不同实体
（GCC4 + clang10）。

## 四、实测证据（全部真跑，2026-12-15）

- **14/14 编译器** 对 `int main(){return 0;}` 编译+运行全 OK（compile_rc=0, run_rc=0）。
- **ICE 复现**：贴 129335 报者例子，选 `GCC 15.3.0`、std=c++23 → `compile_rc=1`，输出含
  `internal compiler error: in tsubst, at cp/pt.cc:16714`。选 clang 13.0.1 → 同样复现 PR139387 崩溃
  （`compile_rc=139` + `PLEASE submit a bug report`）。
- **多编译器对比**：129335 简化用例 gcc11=rc1 / gcc16=rc0 / clang13=rc0 / clang17=rc0（与已有矩阵一致）。
- **矩阵搜索**：P1814R0 → GCC 10 / Clang 19、Clang 官方 "Clang 19 (Partial)"；P1143R2 → constinit
  GCC 10 / Clang 10。
- **页面渲染**：`gopi tool shot` 截图 + vision 确认两 tab 都正常（代码框/下拉/按钮/表格 515 条）。

## 五、踩过的坑（供接手者）

- 源码构建的 clang（16/20/21/22/23）在**链接**时需要显式 `-lstdc++` 与 `-L/usr/lib/gcc/x86_64-linux-gnu/11`
  （本机没有 libstdc++-12-dev，clang 自动探测会找错目录）→ baseArgs() 里统一加了这些。
- clang < 17 **不接受 `-std=c++23`**（要用 `c++2b`）、clang < 15 不接受 `c++20`（用 `c++2a`）→
  `resolveStd()` 用一个空 TU 实测后自动换拼写。
- GCC 16.2.0 运行期要 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`（新 libstdc++）。
- `/usr/bin/chromium-browser` 是 snap wrapper 不可用；截图用 `gopi tool shot`（走 playwright cache 的 chrome）。
- 后台常驻必须用 systemd-run（否则 bash 进程组回收会把 server 一起带走）：`systemd-run --user --unit=godbolt-local ...`

## 六、未做（诚实边界）

- 没有做"一行一行对比多个编译器"的并排视图（当前是选一个编译器跑一次；要对比需手动切换）。
- 没有做交互式点击测试（自动化浏览器驱动本机 chirome 需 systemd-run 起；已用 HTTP API 直测 + screenshot 确认）。
- 矩阵只有 cppreference 主表 + clang official，未解析 gcc-cxx-status.html 的 GCC 官方页（cppreference 已含 GCC 版本列）。
