# HP 验收 · C++14 lang batch-01 (task 01a2c4f9-d9a5-762e-9de0-ec281402ecc8)

- 12 features: 6 支持 / 6 DIFF (worker 报)
- HP 亲自复现（-std=c++14 -O0，ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）:
  - 02 空二进制字面量 `0b`: ftlc=0(warning) gcc=1 clang=1 ✔ → **#1307** https://godbolt.org/z/8rG1enxK4
  - 08 非聚合（基类/私有成员）花括号初始化: ftlc=0(rc5/rc2) gcc=1 clang=1 ✔ → **#1309** https://godbolt.org/z/5dax4Ya54（与既有 #1236 C++11 NSDMI 同族不同触发，已在正文注明）
  - 09 allocator::construct/destroy 缺失: ftlc=1 gcc=0 clang=0（rejects-valid）✔ → **#1310** https://godbolt.org/z/djf4j9vr7
  - 10 [[deprecated("a","b")]] / [[deprecated(1)]]: ftlc=0 gcc=1 clang=1 ✔ → **#1311** https://godbolt.org/z/vx3nGnPze
  - 11 operator delete(void*, char): ftlc=0 gcc=1 clang=1 ✔ → **#1312** https://godbolt.org/z/ffvose884
  - 12 0x'1F 分隔符在基数指示符后: ftlc=0(warning,rc31) gcc=1 clang=1 ✔ → **#1308** https://godbolt.org/z/vqaevG7oP
- 查重: 六条均 0 精确命中（#1212/#1224/#383 为 numeric-literal 警告同族，#1236 为 aggregate 同族，均已在各 issue 正文注明关联）
- 结论: worker 交付真实，6 条新 issue #1307–#1312 关闭本条。
