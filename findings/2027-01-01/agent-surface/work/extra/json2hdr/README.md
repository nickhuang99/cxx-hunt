# json2hdr：JSON → C++ 常量表生成器（第三个 Agent 工具，data 插件）

- `gen.cpp`：`constexpr Schema schema = __load("schema.json");` → 打印 C++ 头文件（kService/kPort/kTimeoutMs/kMaxBody/kBurst/kTags）到 stdout。
- 构建（**0.02 s**）：`/tmp/d19/agent/fp/ftlc-plugins -O2 -o gen gen.cpp`（ftlc-plugins = 0.5.10 + 8 插件自建，30.9MB 静态）。
- 运行：`./gen > schema_gen.h` → 生成 6 个 constexpr + `kTags[]`（输出见 schema_gen.h）。
- 产物验证：`use.cpp`（含 schema_gen.h 并打印）用 ftlc -O2 与 g++ -std=c++23 -O2 各编一次，均输出 `metrics-gw:9100 body=65536 tags=2` rc=0。
- 坑：`__load("schema.json");` 单独一条语句（旧写法）会报 `'__load' does not name a type` —— 必须写成 `constexpr Schema schema = __load("schema.json");`（文档示例也是如此）；JSON 的数组要按目标字段类型写 `std::string_view tags[2]`。
