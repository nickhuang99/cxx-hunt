# P0083R3 — Splicing Maps and Sets（node handle：extract / merge / insert）

## 判定
**支持**

## 为什么引入（[why]）
C++17 前在 map/set 间搬元素必须「拷贝或移动值 + 重新分配节点 + 可能重新哈希」，且**不能改 key**；P0083R3 引入 `node_type`（node handle）：`extract` 把节点连所有权摘出来（map 的 `key()` 可写、`mapped()` 可改），`insert(node)` 零分配接回，`merge(source)` 把不冲突的节点整批搬走、冲突的留在源容器。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/node_handle.html`。

## 用例（case.cpp）
- `map::extract(2)` 后 `nh.empty()==0`、源 size 2、`nh.key()==2`、`nh.mapped()=="two"`；
- **改 key**：`nh.key()=20` → 插入 b，`inserted==1`，position 的 key=20；
- 冲突插入：key 改成 3（b 已有 3）→ `inserted==0`、`ins.node` 仍持有元素（`!empty()` 且 `node.key()==3`）；
- `b.merge(c)`：非冲突节点搬入 b（size 4），冲突 key 4 留在 c（size 1，`c[4]=="FOUR"`）；
- `set` 的 extract + `value()=15` 改值 + insert + merge；迭代器 extract + 重新 insert（返回 iterator）；
- 补充探针（三方一致）：`map::merge` 自合并是 no-op（size 保持）、`set::merge` 自合并 no-op、`extract(不存在key)` 返回空 node handle、`multiset` merge 重复值也搬运、`unordered_map::merge`。

## 实测（-std=c++17 -O0）
| 编译器 | cc/run | stdout md5 |
|---|---|---|
| gcc 16.2.0 | 0/0 | 6b0121b97cb8 |
| clang 23.1.7 | 0/0 | 6b0121b97cb8 |
| ftlc 0.5.5 | 0/0 | 6b0121b97cb8 |

stdout：`0 2 two\n1 20 two 3\n0 0 1\n4 1 FOUR\n1\n4 1\n15 20 30 40 \n2 1\n`
FTM：`__cpp_lib_node_extract` 三方 201606L。
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- 复现：`python3 ../run_batch.py <feature-id>`（逐命令见 cmd.txt）
