# std::any (P0220R1) — 三方实测（C++17）

## 判定
**支持**

## 为什么引入（[why]）
C++17 前类型擦除容器要自己写基类+模板派生（或 `boost::any`）；P0220R1 提供小对象优化+堆回退的统一值容器。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/any.html`

## 用例
- `case.cpp`（md5 `275354a30be5` 三方一致）：默认空、`has_value`、`type() == typeid(int)`、`any_cast<exact>`、错误类型抛 `bad_any_cast`、指针形式 `any_cast<int>(&a)` 匹配/不匹配/空 any 三种返回、`swap` 后类型互换、`reset()`、`in_place_type<vector<int>>` 初始化列表、`emplace<vector<int>>(5,7)` 返回引用 `vec2_size=5 v0=7`、深拷贝 `copy_type_same=1`、200 字节大对象（堆回退）`big_len=200`。
- 注：最初用例里打印了 `type().hash_code()`（不同实现值不同，gcc -1233789434 vs ftlc 4234000），这不是标准约束的值——已删去，改测 `a.type() == typeid(int)` 的语义相等。

## 环境与复现
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- stdout 全文见 `result.txt`，逐命令见 `cmd.txt`；复现：`python3 ../run_batch.py <feature-id>`

