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
1. **编译 / 运行** tab：C++ 代码 textarea + 编译器下拉（13 个，全源码构建）+ std 下拉 + 「运行」勾选框 + 编译/运行按钮。
   - POST `/run` {code, compiler, std, mode} → 返回 compile_rc / run_rc / output(诊断原文) / stdout / stderr / dur_ms。
   - 页面原样回显诊断，含 `internal compiler error: ...` 这类 ICE 原文（这就是操作员要的"试金石"）。
2. **官方支持矩阵查询** tab（也可用 `http://127.0.0.1:8123/#matrix` 直接打开）：
   - 搜索框按 P-number（如 P1814R0 / P1143R2）、feature 名（constinit / deducing this）或版本号过滤。
   - 表格 5 列：Paper / Feature / GCC / Clang(cppref) / Clang 官方。
   - 数据来自本地快照（`assets/`，从 `study/official-support-matrices/` 复制，不每次联网）：
     `cppreference-compiler-support.html`（515 条，GCC/Clang 列）+ `clang-cxx-status.html`
     （240 条，补充每条的官方 Clang 版本判定，如 `Clang 19 (Partial)`）。

## 三、编译器清单（13 个，全部源码构建；2026-12-15 操作员指令去掉全部官方二进制）

**2026-12-15 操作员指令**：不再使用任何官方下载的 LLVM 二进制，全部改用本机源码构建。
四个官方 LLVM 二进制目录（`install/clang-{20,21,22,23}-bin/`，共 46G）已**删除**。

- gcc 11.4.0（system）/ 14.4.0 / 15.3.0 / 16.2.0（source build）
- **ftlc 0.5.5（2026-12-30 加）**：`/mnt/sda2/clangdev/ftlc/bin/ftlc`，label `ftlc 0.5.5 (x64-linux, 2026-12-30)`。ftlc 走自己的参数路径（不加 gcc-11 的 -isystem/-L/-lstdc++，因其自带 prelude/runtime 且静态链接）；`-std=c++20/23/26` 都可（ftlc 内部 C++ 一律 C++23，-std=c++26 才开 C++26 特性）；mode=compile 时加 `-fsyntax-only`，mode=run 时先编译到 /work/a.out 再在只读沙箱里跑。实测：/run ftlc cout<<42 mode=run → compile_rc 0/run_rc 0/stdout "42"/74ms；#1180 复现用例 → compile_rc 1 `creating array of 'void'`。
- 下拉共 14 个编译器（13 个 gcc/clang + ftlc）。
- clang 13.0.1（source build, assertions ON）— 唯一 13 版构建（`build/clang-13.0.1-asserts`）
- clang 14.0.6 / 15.0.7 / 16.0.6 / 17.0.6（source build）
- clang 20.1.8 / 21.1.8 / 22.1.8（source build, assertions ON，`/mnt/sda2/clangdev/build/...`）
- clang 23.1.7（source build, assertions ON，`/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23`）

13/13 实测编译+运行 hello 全 OK（compile_rc=0, run_rc=0）。

**与 compilers.sh 的关系**：`tools/compilers.sh` 同步改（13 改源码 asserts 路径、删重复的 23.1.7-assert 行）。
`PROJECT.md` 的 "All 15 compiler binaries" 清单里 4 条官方二进制路径也已改为源码构建路径。

## 四、实测证据（全部真跑，2026-12-15）

- **13/13 编译器（全源码构建）** 对 `#include <iostream>` hello 编译+运行全 OK（compile_rc=0, run_rc=0）。（2026-12-15 晚按 PROJECT.md 15 条清单对齐后重测）
- **ICE 复现**：贴 129335 报者例子，选 `gcc 15.3.0 (source build)`、std=c++23 → `compile_rc=1`，输出含
  `internal compiler error: in tsubst, at cp/pt.cc:16714`。选 `clang 13.0.1` → 同样复现 PR139387 崩溃
  （`compile_rc=139` + `PLEASE submit a bug report`）。
- **多编译器对比**：129335 简化用例 gcc11=rc1 / gcc16=rc0 / clang13=rc0 / clang17=rc0（与已有矩阵一致）。
- **矩阵搜索**：P1814R0 → GCC 10 / Clang 19、Clang 官方 "Clang 19 (Partial)"；P1143R2 → constinit
  GCC 10 / Clang 10。
- **页面渲染**：`gopi tool shot` 截图 + vision 确认两 tab 都正常（代码框/下拉/按钮/表格 515 条）。


## 四点一、HTTP API（JSON 结构）

`POST /run` 的请求体字段（**注意是 `mode`，不是 `run`**；第一次传 `run:true` 会得到 `mode:"compile"`）：

```json
{"code": "<C++ 源码>", "compiler": "<下拉里的 label，如 'gcc 15.3.0 (source build)'>",
 "std": "c++20 | c++23 | c++17 | c++26 | c++14", "mode": "compile | run",
 "extra": "", "timeout": 15}
```

响应字段：

```json
{"ok": true, "compiler": "gcc 15.3.0 (source build)", "std": "c++23", "mode": "compile",
 "compile_rc": 0, "run_rc": null, "stdout": "", "stderr": "", "output": "<诊断原文>",
 "dur_ms": 26, "err": ""}
```

- `mode:"compile"` → 加 `-fsyntax-only`，不链接、不运行，`run_rc` 为 null。
- `mode:"run"` → 编译链接并运行，报告 `run_rc` 与 `stdout`。
- `output` 是编译诊断（英文，因为 ccEnv 强制 `LC_ALL=C LANG=C`；不设则受宿主 `LANG=zh_CN.UTF-8`
  影响变成「编译器内部错误：在 tsubst 中，于 cp/pt.cc:16714」）。
- `compiler` 也接受 `ver`（`15.3.0`）、`path`（绝对路径）作为别名；页面用的是 `label`。

其他端点：`GET /api/compilers`（13 条）、`GET /api/matrix`、`GET /healthz`。

## 四点二、矩阵 `clang_official` 的口径

`GET /api/matrix` 的每条 feature：`paper / feature / gcc / clang` 四列来自
`cppreference-compiler-support.html`（515 条），`clang_official` 来自 `clang-cxx-status.html`
（240 条，按 **P-number 精确匹配**才填：即该页列出的 paper 才有值）。

⇒ 515 条里 **144 条**有 `clang_official`，其余 **371 条为空**，是因为 clang 的 cxx_status 页
没有收录那个 P-number（或收录的是另一版号），**不是解析失败**。页面上的「Clang 官方」列因此
对 371 条留空，对 144 条给出如 `Clang 19 (Partial)` / `Clang 17` / `No` 的判定。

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

## 七、公网（2026-12-28，nick 点头后由 PM 上线）

- 地址：**https://gcc.staroceans.com/**（digital 209.38.5.80 上 nginx 站点 + certbot 证书 + `limit_req` 6r/min）
  → nginx 反代到 digital 本机 127.0.0.1:18125 → SSH 反向隧道 → HP 127.0.0.1:8123（godbolt-local）。
- HP 侧两个持久 systemd user unit（enabled, Restart=always）：
  - `godbolt-local.service`：二进制 `/home/nick/bin/godbolt-local`（不再放 /tmp），
    `-sandbox=true -workroot=/home/nick/godbolt-work`，监听 0.0.0.0:8123。
  - `godbolt-tunnel-digital.service`：`ssh -R 127.0.0.1:18125:127.0.0.1:8123 root@209.38.5.80 -p 422`（key `/home/nick/.ssh/do_id_ed25519`）。
- 沙箱（main.go 2026-12-28 改，旧版备份 main.go.bak-before-sandbox-1228）：
  - 每个请求的编译与运行都在 `bwrap --unshare-all --die-with-parent --ro-bind /usr /lib /lib64 /bin /sbin /etc
    --ro-bind /mnt/sda1 /mnt/sda2 --proc /proc --dev /dev --tmpfs /tmp --bind <每请求临时目录> /work --chdir /work`
    内进行（运行阶段 /work 为 ro-bind）；每请求目录建在 `/home/nick/godbolt-work` 下。
  - `extra` 字段只允许固定白名单 `allowedExtraFlags`（-O0/1/2/3、-Os、-Wall/-Wextra/-Werror/-pedantic、-g、-pthread、
    -fno-exceptions、-fno-rtti、-fconcepts-diagnostics-depth=2）；其它值返回 400。
  - 说明：`-sandbox` 与 `-workroot` 两个 flag 可关/改（默认开、默认 /home/nick/godbolt-work）；PATH 寻址（bwrap）需在 unit 的 PATH 里。
- 实测（2026-12-28 20:07）：`GET https://gcc.staroceans.com/healthz` → 200 `ok`；
  `POST /run` {gcc 16.2.0, c++20, mode=run, `std::cout<<42`} → ok:true, compile_rc 0, run_rc 0, stdout "42", 935ms。
- 回归提示：页面 JS 的 `/run` 与 `/api/matrix`、Go 路由全是绝对路径，子域名部署（当前）无需改页面；
  若改到子路径须 nginx 去前缀或改 JS+路由。
