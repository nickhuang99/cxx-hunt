# push-range-edge — 判定: 拒绝

**特性**：push_range (P1206R7) | **page**：`container/priority queue/push range`
**为什么引入**：negative/edge case: push_range with an element range whose value_type does not convert to T must be rejected.
**引用**：cppreference 本地镜像 `en/cpp/container/priority_queue/push_range.html` ; ISO 草案 /tmp 本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P1206R7)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++ -lm`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 1 | NR | none | `` |
| clang 23.1.7 | 1 | NR | none | `` |
| ftlc 0.5.5 | 1 | NR | none | `` |
- gcc_err: `case.cpp:4:53: error: no matching function for call to 'std::priority_queue<int>::push_range(std::vector<std::__cxx11::basic_string<char> >)'`
- clang_err: `case.cpp:4:43: error: no matching member function for call to 'push_range'`
- ftlc_err: `case.cpp:4:43: error: cannot convert 'std::string' to 'int'`

## 判定依据（拒绝）
- 用例确为非法：gcc / clang / ftlc 三方都拒绝（cc=1），只是错误措辞不同 → 拒绝（不合法），不是 DIFF。

