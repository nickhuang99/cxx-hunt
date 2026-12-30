# HP 验收 · C++20 lang batch-03 (task 01a2c4f9-cdeb-736c-8edd-0e097f576cd3, commit ce9114f)

- 17 features: 11 支持 / 1 ftlc-unsupported(modules P1103R3) / 5 DIFF (worker 报)
- HP 亲自复现（/tmp/hpv，ftlc 0.5.5 + gcc 16.2.0 + clang 23.1.7, -std=c++20 -O0）:
  - 02 p1073r3 &consteval: ftlc=0 run 0, gcc=1, clang=1 → 复现 ✔ **#1279** godbolt https://godbolt.org/z/jWMc55PEv
  - 04 p1141r2 requires on non-templated free fn: ftlc=0 run 0, gcc=1, clang=1 → 复现 ✔ **#1280** https://godbolt.org/z/on161EsMb
  - 06 p1327r1 typeid(*nullptr) in constexpr: ftlc=0 run rc=134 (SIGABRT bad_typeid), gcc=1, clang=1 → 复现 ✔ **#1281** https://godbolt.org/z/KbcToTbo6
  - 07 p1330r0 inactive union member in constexpr: ftlc=0 run rc=65, gcc=1, clang=1 → 复现 ✔ **#1282** https://godbolt.org/z/7vxPsczzf
  - 08 p0912r5 std::terminate without <exception>: ftlc=0 run 0, gcc=1, clang=1 → 复现 ✔ **#1283** https://godbolt.org/z/dbb1edYsn
- 03/05/04 等其它 DIFF 说明: batch-result 中 02/04/06/07/08 共 5 条 DIFF 全部提 issue；modules 为 ftlc 明确 unsupported（不算 bug）
- 查重: 5 例 GitHub search 无重复（closest #1225/#360/#1171/#239/#3 均不同）→ 全为新 issue
- 结论: worker 交付真实，5 条新 issue #1279–#1283 关闭本条
