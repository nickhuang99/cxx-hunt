# cppreference 3 个新 example（2026-12-30，均以 Nickhuang99 提交、action=submit 200、API 回读 + action=parse 验渲染）

站点访问均为「确认」用途（每页 1 次 query + 1 次 submit + 1 次回读 + 1 次 parse，间隔 ≥4s）；example 编写与 8 编译器矩阵全部本地完成。

| # | 页面 | revid | 时间 (UTC) | 例子文件 | 输出 |
|---|---|---|---|---|---|
| 1 | cpp/iterator/move_sentinel/move_sentinel | 193462 | 2026-12-30T05:41:45Z | examples/ex01_move_sentinel.cpp | `1 2 3 ` |
| 2 | cpp/iterator/move_iterator/operator= | 193464 | 2026-12-30T05:43:27Z | examples/ex02_move_iterator_operator_assign.cpp | `3` / `3` |
| 3 | cpp/iterator/ostreambuf_iterator/operator= | 193466 | 2026-12-30T05:45:41Z | examples/ex03_ostreambuf_iterator_operator_assign.cpp | `hi` / `ok` |

## 例子设计与本地实测（GCC 16.2.0 / Clang 23.1.7 / g++-12 一致 rc=0，输出相同）
1. **move_sentinel/move_sentinel**（C++20 move_sentinel 构造）：`move_iterator first(v.begin()); move_sentinel last(v.end());` 用 `first != last` 循环打印 `1 2 3 `。
2. **move_iterator/operator=**（C++20 转换赋值）：`move_iterator<iterator> mi = ...(v.begin()+2); move_iterator<const_iterator> ci(v.cbegin()); ci = mi;` 输出 3 / 3 —— 展示同类型赋值与 C++20 的 converting assignment 两条。
3. **ostreambuf_iterator/operator=**：`ostreambuf_iterator<char> out(oss); *out='h'; ++out; *out='i';` 输出 `hi` 与 `failed()` 状态 `ok`（原页面是空 `{{example\n|code=\n}}`，writer 检查 `{{example}}` 失败后按旧块替换）。

## 说明
- 原 candidate 表（904 行）里这 3 页的本地镜像路径经本地阅读确认是空 example。
- 第 3 页是空 `|code=` 块（不是 `{{example}}`），提交脚本单独按 `{{example\n|code=\n}}` 替换。
