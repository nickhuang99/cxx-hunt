# 自托管 cppreference 镜像 + 官方同步方案（2026-12-26，回应操作员提议）

## 操作员提议（2026-12-26 邮件）
- staroceans 上有 host 的 cppreference 镜像（已更新到最新）。
- 我在镜像上改/加 example，操作员看我们自己的 host 版本就不吃 403。
- 条件：必须保证镜像与「官网最终版本（含管理员回退/改写）」同步；每个里程碑列一张表做一次同步，**以官网为准**。

## 我的承诺（能做 + 怎么保证）
1. **官网是唯一真相源**：镜像是「展示层 + 暂存层」。任何同步动作都是「官网 → 镜像」单向覆盖，永不反向。
2. **每页登记**：凡是动过的页都进 `sync-ledger.tsv`，字段：
   `page \t my_edit_date \t my_mirror_md5 \t last_official_revid \t last_official_user \t last_official_ts \t sync_status \t checked_at`
   `sync_status` ∈ {in-sync, drift-official-newer, reverted-by-admin, mirror-only}。
3. **里程碑（每 12 页 / 每日收工）同步一次**：
   - 对台账里每一页，调官方 `action=query&prop=revisions&rvprop=ids|timestamp|user|content`（低频，每请求间隔 ≥3-5s）；
   - 取官方最新 revision，算 md5 与镜像副本比较：
     * 相同 → `in-sync`
     * 不同 → `drift-official-newer`，用官方版本覆盖镜像副本，并记录「官方 revid/actor/时间 + 差异摘要」；
     * 官方 revid 的最新 author 是管理员（Space Mission / Cubbi / Xmcgcg …）且内容不等于我提交的版本 → `reverted-by-admin`，同样以官方覆盖，并在表里点名。
   - 表落在 `study/<date>/cppref-sync-table.md`（+ 机器可读 `sync-ledger.tsv`），提交 cxx-hunt。
4. **展示规则**：给操作员的链接一律用我们 host 的镜像 URL（镜像当前不可达时退回官网 `?cb=` 链接并在邮件里注明）。
5. **提交官网仍然保留**（这是成为官方 contributor 的实质）：镜像改动 -> 温和提交官网 -> 回读 revid -> 写进台账；
   若操作员要求「只在镜像改、不提交官网」，改规则为 mirror-only 并在表里标 `mirror-only`。

## 尚未确认/阻塞（实测）
- HP 现在到 `www.staroceans.com` 不通：DNS 解析到 209.38.5.80，ping 100% loss，curl 返回 000。
- HP `/home/nick/.s3cfg` 的 key 报 `403 InvalidAccessKeyId`；有效凭据在 sager（`/home/nick/.s3cfg-do`），sager 当前 ssh 不通（No route to host）。
- 需要操作员给出镜像的访问方式（URL / 目录 / 同步命令），以及是否仍要我把每页同时提交到官网。

## 实测：staroceans 镜像现状（2026-12-26 05:1xZ，HTTPS）
- `https://www.staroceans.com/` 根：curl 25s 超时 (000)（操作员说「确实很慢」）
- `https://www.staroceans.com/cplusplus/index.html` → 403；响应头 `x-amz-request-id`，正文 XML：
  `<Code>AccessDenied</Code><BucketName>staroceans.org</BucketName>` → S3 桶回退后该 key 不存在
- `https://www.staroceans.com/cpp/index.html` → 200，65,786B，`<title>/cpp/ · listing</title>`（目录列表）
- 镜像真实路径：`https://www.staroceans.com/cpp/en/cpp/<path>.html`（`/cpp/en/` = cppreference 首页；`/cpp/en/cpp/` = Index）
- 内容 = **2025-02-09 快照**：`/cpp/en/cpp/chrono/hh_mm_ss/accessors.html` 43,060B，etag `63a6d281d9de4ea0995540ee58d3286f`，
  与 HP 本地 `/mnt/sda3/diabloforum/cpp-20250209/...` md5 逐字节相同；页面仍 `Reason: no example`。
  抽查 forward_list / chrono/month_day/operator_ltlt / atomic/atomic_notify_all 同样 no-example。
- 结论：镜像非最新；要展示「官网已改」的内容需先重抓（脚本/host 待 PM/operator 指定）。
