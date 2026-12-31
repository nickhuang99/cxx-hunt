# 11-time-zone-link-operator-cmp - operator==(time_zone_link)

**判定：拒绝**

- **feature**：operator==(time_zone_link)（P1614R2 (C++20)）
- **page**：cppreference `en/cpp/chrono/time zone link/operator cmp.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/time zone link/operator cmp.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2cbce-af76-7301-80f7-88d4a6099b27/findings/2026-12-30/ftlc-campaign/tasks/lib-122/11-time-zone-link-operator-cmp/case.cpp:4:51: error: no matching function for call to 'std::chrono::time_zone_link::time_zone_link(<br`
- clang error: `/home/nick/workspace/01a2cbce-af76-7301-80f7-88d4a6099b27/findings/2026-12-30/ftlc-campaign/tasks/lib-122/11-time-zone-link-operator-cmp/case.cpp:4:41: error: no matching constructor for initialization of 'std::chrono::time_zone_link'`
- ftlc error: `/home/nick/workspace/01a2cbce-af76-7301-80f7-88d4a6099b27/findings/2026-12-30/ftlc-campaign/tasks/lib-122/11-time-zone-link-operator-cmp/case.cpp:4:13: error: FTLC does not support a time-zone database (time zones other than UTC)`
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-122-e578ybjn。
