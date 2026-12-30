# 07-stack — stack::stack

**判定：DIFF**

- **规范**：C++23；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++23 -O0
- **实测**：gcc cc=1 / clang cc=1 / ftlc cc=0 ; run_same=n/a
  - gcc err: `tasks/lib-017/07-stack/case.cpp:5:57: error: no matching function for call to 'std::stack<int>::stack(std::vector<int>&)'`
  - clang err: `tasks/lib-017/07-stack/case.cpp:5:54: error: no matching constructor for initialization of 'std::stack<int>'`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：stack 构造穿透：非法形式 stack<int>(vector<int>&)（默认 Container 是 deque，vector 不可转换）gcc/clang 拒、ftlc 经无约束 C2 模板构造接受 → DIFF（repro_min.cpp；probe_queue/probe_move 同根；probe_valid 合法形式三方一致）
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-5878mbxh

**DIFF 说明**：`std::stack`（cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/stack/stack.html`）的构造函数只有
`stack()` / `explicit stack(const Container&)` / `explicit stack(Container&&)` / 拷贝移动 / `stack(InputIt, InputIt)`(C++23) /
allocator 系列 / `stack(std::from_range_t, R&&)`(C++23) —— **没有**接受任意 range 的构造函数。默认 `Container = std::deque<int>`，
`std::vector<int>&` 不能转换为 `std::deque<int>`，故 `std::stack<int> s(v)` 应为 ill-formed（[container.adaptors]）。
实测：gcc 16.2.0 cc=1 / clang 23.1.7 cc=1 / ftlc 0.5.5 cc=0（运行输出 `3 3`）。
根因：ftlc `src/rt/prelude/adaptors.hpp:26-27`（stack）与 `:95-96`（queue）有一个无约束模板构造函数
`template <class C2> requires requires(const C2& x) { x.begin(); x.end(); } explicit stack(const C2& x) : c(x.begin(), x.end()) {}`
—— 只要 C2 有 begin/end 就接受，既不要求 C2 是 Container，也不限于 `std::from_range`。
- `repro_min.cpp`：最小复现（stack<int> s(vector<int>&)）gcc_cc=1 clang_cc=1 ftlc_cc=0，ftlc 输出 `2 2`
- `probe_queue.cpp`：同根（queue<int> q(vector<int>&)）1/1/0，ftlc 输出 `2 1`
- `probe_move.cpp`：`stack<int> s(std::move(v))` 1/1/0，ftlc 输出 `2 2`
- `probe_valid.cpp`：合法形式（显式 Container 的 const&/&&/迭代器对）三方 cc=0 同输出 `3 3 0`
- `dedup-search.txt`：本地 1274-issue 快照 + GitHub search API 四个查询全 0 命中 → 新候选
- `issue-draft.md`：issue 草稿（accepts-ill-formed）
