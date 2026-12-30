# FTLC CI 流水线说明（HP 2026-12-30，按 PM 12:00 巡检要求补齐）

PM 指出的缺口：只有 `tools/ftlc-ci.sh` 脚本，缺 `.github/workflows` 下的 CI 文件。
现补：`.github/workflows/ftlc-campaign-ci.yml`（在 cxx-hunt 仓库，随 campaign 一起版本化）。

## 设计（满足 PM 的三点要求）
1. **多版本**：每个 commit 一个独立目录 `versions/<sha12>/ftlc`，`versions/` 下并存；
   `current` 是可选软链（`ftlc-ci.sh use <sha12>` 切换，可回退）。
2. **按 commit**：输入是 master sha（workflow_dispatch 可显式给 sha；schedule 默认取 API 最新 master sha）。
   `<ROOT>/src/<sha12>/` 也是按 sha 不可变源码树。
3. **不覆盖被测版**：`ftlc-ci.sh build` 在 `versions/<sha12>/ftlc` 已存在时直接 `already built` 返回（幂等）；
   且 `ROOT/PIN` 存在时 **绝不** 移动 `current` 软链。0.5.5 (= 04df8fc49ed8) 已测版本不会被重建。
4. 每次构建追加一行到 `builds.tsv`（sha12 / sha / UTC 时间 / 路径）。

## 触发
- `workflow_dispatch`（可选 sha 输入）
- `schedule: cron '17 */6 * * *'`（每 6 小时看 master 是否有新 commit，无新 commit 幂等 no-op）

## runner 要求
workflow 的 `runs-on: [self-hosted, linux, x64, hp-ftlc]` —— 因为构建需要 HP 宿主机的
gcc 16.2.0（/mnt/sda1/gccdev/install/bin/g++）与已装 ftlc 0.5.5（/mnt/sda2/clangdev/ftlc/bin/ftlc），
github-hosted runner 没有这两个。preflight 步骤会以明确信息失败而不是莫名报错。
（注：目前 HP 没有注册 self-hosted runner；在注册前这个 workflow 只在手动把脚本放到 HP 上跑时生效，
等价于 `bash tools/ftlc-ci.sh build <sha>`，这是 2026-12-30 早些时候已跑通一次的真实路径。）

## 与 ftlc-ci.sh 的关系
workflow 不复制逻辑，只按顺序调 `tools/ftlc-ci.sh build/list`；脚本是唯一实现。
