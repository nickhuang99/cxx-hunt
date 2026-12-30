# P0084R2 — emplace* 返回类型从 void 改为 iterator/reference

## 判定
**支持**

## 为什么引入（[why]）
C++11 的 `vector::emplace_back` 等返回 void，因此「插入后立刻使用/修改该元素」要么重新求索引（在 `emplace` 指定位置时尤其易错）要么先算下标；P0084R2 让顺序容器 `emplace/emplace_back/emplace_front` 返回**指向新元素的迭代器/引用**（`deque/vector/list` 的 `emplace_front/back` 返回 `reference`；`map/set` 的 `emplace` 保持 `pair<iterator,bool>`）。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/vector/emplace.html`、`deque.html`、`list.html`。

## 用例（case.cpp）
- `vector<string>::emplace(v.end(), "abc")` 返回迭代器（`it==v.begin()`）；
- `string& ref = v.emplace_back(3,'x')` —— 直接绑定到引用并检查 `&ref == &v[1]`；
- `emplace(v.begin(), "zero")` 返回 begin；
- `deque`: `int& di = emplace_front(1)`、`int& dj = emplace_back(3)`、`emplace(begin()+1, 2)` 返回迭代器；
- `list`: `int& lr = emplace_back(1)`、`emplace(begin(), 0)`；
- `map`: `emplace(1,"one")` → `pair<iterator,bool>`（second=1）；`emplace_hint` 返回 iterator；
- `set`: `emplace(5)` → `pair<iterator,bool>`（`*si.first=5`、`si.second=1`）；`emplace_hint` 返回 iterator；
- `forward_list::emplace_after`（不在 P0084R2 改动范围，只验证可用）。

## 实测（-std=c++17 -O0）
| 编译器 | cc/run | stdout md5 |
|---|---|---|
| gcc 16.2.0 | 0/0 | dcd0aaa2c85e |
| clang 23.1.7 | 0/0 | dcd0aaa2c85e |
| ftlc 0.5.5 | 0/0 | dcd0aaa2c85e |

stdout：`1 abc 1\nxxx 1\nzero 1\n1 2 2 3\n1 0 2\n1 one 1\n2 two\n5 1 6 2\n1\n`
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- 复现：`python3 ../run_batch.py <feature-id>`（逐命令见 cmd.txt）
