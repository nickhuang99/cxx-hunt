# HP 验收 · C++26 lib batch-02 (task 01a2c4f9-e97d-736d-b66f-b2bcb0d45a68, commit e64682b)

- 21 features: 8 支持 / 1 拒绝(linalg) / 1 拒绝(runtime_format) / 5 ftlc-unsupported (freestanding 5 条) / 6-7 DIFF
- HP 亲自复现（-std=c++26 -O0，ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7(-isystem libstdc++-11)）:
  - p2264r7 assert 变参: ftlc=0 gcc=1 clang=1 → **#1333** https://godbolt.org/z/vYG1vo5xr
  - p2548r6 copyable_function=function alias: ftlc=1 gcc=0 clang=1 → **#1334** https://godbolt.org/z/Ee8sz6eGn
  - p2714r1 bind_front<&add>: ftlc=1 gcc=0 clang=1 → **#1335** https://godbolt.org/z/qhnva965e
  - p2819r2 complex→tuple conversion: ftlc=1 gcc=0 clang=1 → **#1336** https://godbolt.org/z/vYbE3Ycc6
  - p2868r3 is_always_equal 未移除: ftlc=1 gcc=0 clang=1 → **#1337** https://godbolt.org/z/ahYd8c618
  - p2546r5 <debugging>: ftlc=1 gcc=1(链接未找到)、clang=1(头不存在) → 三方都不可用，仅 gcc 需 -lstdc++exp，非 ftlc-only → 不提交
- 查重: 5 条无精确命中（#1050 is_always_equal 相关不同题、#701 FTM 无关）
- 注: 本批 clang 列多用 libstdc++-11 头（不认 C++26 新符号），各 issue 表已注明；ftlc vs gcc 分歧为主证据。
