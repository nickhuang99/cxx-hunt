# HP 验收 · cpp17-lib-batch-14（task 01a2c666-5acd-7d87-9b3c-ac885cf7d1b5，C++17 container 20 成员）

- 20 成员：6 支持 + 14 DIFF（10 条归 known #1413/#1414/#1415/#1416；4 根因 → **4 条新 issue**）
- HP 亲测（-std=c++17 -O0，0.5.5 / 0.5.6 / gcc 16.2 / clang 23.1.7+gcc16 头）10/13/14/17 四例 repro_min 全部 ftlc55=0 ftlc56=0 gcc=1 clang=1
  - **#1596** `<=>` 记号 与容器 operator<=> 在 -std=c++17 下被接受（10 multimap、20 deque 同根），godbolt ejr3K6xo6
  - **#1597** `<format>` / std::format（C++20）在 -std=c++17 可用（13 stack-formatter 命中），godbolt rjoex1vjb
  - **#1598** std::erase_if(unordered_map/unordered_set)（C++20 P0458R2）在 -std=c++17 被接受（14、18），godbolt zxGW9xK6q / KvrjrEhr6
  - **#1599** unordered_map::insert_range（C++23 P1206R7）在 -std=c++17 被接受（17），godbolt chq18YTTW
- 其余：01/04/09 deduction-guides→#1413；02/05 extract→#1414；03/06 merge→#1415；07 insert_or_assign→#1416
- 结论：worker 交付真实；4 条新 issue 正文含 godbolt 短链 + Dedup。
