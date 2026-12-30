# 02-forward-list — forward_list — 支持

**Feature**: forward_list  
**cppreference page**: std::forward_list  
**Standard**: N3337 23.3.4 / cppreference cpp/container/forward_list  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
单向链表，节点少一个反向指针，适合只前向遍历、任意位置 O(1) 插入删除的场合。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（对应条目名见上）
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-09.features.txt`

## 用例与结果
case 覆盖 push_front/emplace_after/insert_after(count)/pop_front/erase_after/reverse/sort/unique/merge/remove/clear；三方 md5 d6e4b8fb58d5 一致。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
