# issue-draft — known #1080 item 3: random_device copyable

状态：**known #1080，不新开 issue**（HP 复核用）

## 最小复现
`min_repro_copy.cpp`（本目录）—— 三方 -std=c++11 -O0，实测见 `result.txt` / `cmd.txt`。

## 结论
`std::random_device b(a);` —— [rand.device] synopsis 声明 copy ctor / copy assign = delete。gcc 16.2.0 与 clang 23.1.7 编译拒绝（deleted function），ftlc 0.5.5 -std=c++11 -O0 接受并运行（输出 `copied ...`）；`std::is_copy_constructible<std::random_device>::value` gcc/clang=0、ftlc=1。
与 open issue #1080 item 3 一致 → **不新开 issue**。（另记：非法 token `std::random_device("definitely_not_a_token")` gcc/clang 抛异常而 ftlc 不抛；token 语义 implementation-defined，#1080 未列，按能力记录，不单独判 DIFF。）
