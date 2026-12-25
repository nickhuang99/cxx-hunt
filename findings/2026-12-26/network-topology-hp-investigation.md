# 网络拓扑 / HP 连通 / staroceans 访问 —— HP 侧实测（2026-12-26 05:15–05:35Z）

## 1. 网络拓扑（ip / nmcli / route 实测）
- **HP (nick-HP)**：两个接口同时在线，**同一个 IPv4 192.168.1.5/24**
  | 接口 | MAC | NM 连接 | 方法 | 地址 | 网关 | metric |
  |---|---|---|---|---|---|---|
  | eno1（有线） | f4:39:09:c9:f0:9c | Wired connection 1 | manual（静态） | 192.168.1.5/24 | 192.168.1.1 | 100 |
  | wlo1（无线） | dc:a2:66:46:60:4d | 1701 | auto（DHCP） | 192.168.1.5/24 | 192.168.1.1 | 600 |
  DHCP4.OPTION：ip_address=192.168.1.5，dhcp_server_identifier=192.168.1.1，dhcp_lease_time=86400。
  两条默认路由并存（有线优先）。
  **所以「WiFi 与有线同 IP」= 有线手工 static .5 + 无线从光猫 DHCP 又拿到同一个 .5**（不是光猫 MAC 保留）。
- **sager**：enp0s31f6 192.168.1.12（metric 100）+ wlp109s0 192.168.1.4（DHCP）——双网口双地址
- **zbook**：enp0s25 192.168.1.9（metric 100）+ wlo1 192.168.1.6（DHCP）——双网口双地址
  → 三台里只有 HP 是「双网口同一 IP」，sager/zbook 各有两个地址。
- **网关 / DHCP**：全网 default via 192.168.1.1（唯一网关、唯一 DHCP），HP 无线 DHCP 服务器标识也是 192.168.1.1。
- **风险**：DHCP 池 .2–.254、无 MAC 保留，而 HP .5 / sager .12 / zbook .9 都是 manual 静态且落在池内 → 理论冲突。
  根治：光猫把 poolStart 抬到 .20，或做 MAC 保留。
- HP 上还有一段失效旧配置 `/etc/network/interfaces` 指 192.168.2.116（不生效但会误导）。

## 2. HP 连通（有线重新插上后）
- sager → HP：ping 192.168.1.5 0.602 ms；`ssh nick@192.168.1.5 hostname` → nick-HP
- zbook → HP：ping 0.970 ms；ARP `192.168.1.5 dev eno1 lladdr f4:39:09:c9:f0:9c REACHABLE`
- HP → sager(.12) / zbook(.9) / searchbot(IPv6) 全 OK；到 searchbot 的隧道 `ssh -R 127.0.0.1:2223:127.0.0.1:22 searchbot` pid 1971054 自 2026-12-26 01:05:39 ESTAB
- searchbot 侧 `127.0.0.1:2223` LISTEN（sshd pid 2931484）；其 /root/.ssh/id_ed25519_tunnel 公钥确在 HP authorized_keys；
  但用该 key -p 2223 ssh HP 有一次 timeout（exit 124），另一次无 key 报 Permission denied(publickey,password) → 隧道本身通，SSH 握手偶慢。

## 3. staroceans 访问
- `https://www.staroceans.com/` → 200，0.76–4.05s（操作员插回网线后恢复；之前 25s 超时 000 是在有线异常期）
- DNS 只有 A 209.38.5.80，无 AAAA：`curl -6` = 000（纯 IPv4 站）
- `/cpp/index.html` → 200（目录列表）；`/cpp/en/cpp/<page>.html` = cppreference 镜像
- `/cplusplus/index.html` → 403，`x-amz-request-id` + XML `<Code>AccessDenied</Code><BucketName>staroceans.org</BucketName>`
  → S3 回退，桶里没有这个 key（不是 nginx `index.html` 配置问题）
- 内容/上传时间（s3cmd 实测）：
  - AWS S3 `staroceans.org`：`/cpp` 6754 对象、`/cxx` 3527 对象，多数 2026-12-16/17
  - DigitalOcean Spaces（`/home/nick/digitalocean/.s3cfg-do`）：`/cpp` 7289 对象、`/cxx` 3527 对象，`cxx/index.html` 2026-12-22 04:09
  - 两云的 `/cpp` 仍是 **2025-02-09 快照**（accessors.html md5 63a6d281…；本地同）；`/cxx` 是 eel.is **2026-12-02** 版（md5 f285afd1…）

## 4. HP 本地镜像 vs sager 镜像（全量 md5）
- `cpp-20250209`：HP 6756 文件 353,079,516 B；sager 6754 文件 348,686,353 B。
  全量 md5 比对：**只差 HP 多 2 个**（cppreference-doxygen-local.tag.xml / -web.tag.xml），其余 6754 个逐字节一致。
- `cxx-2026-12-02`：HP = sager = 3527 文件 182,154,332 B，**md5 0 差异**。
→ 本地镜像两端已一致，没有「HP 更新版本」可同步；要「最新」需从官网重抓。
