# 08-make_shared — std::make_shared / std::make_shared_for_overwrite

- **判定**：**支持**
- **页面/规范**：cppreference 本地 `memory/shared_ptr/make_shared.html`（`make_shared` since C++11，数组重载 since C++20；`make_shared_for_overwrite` since C++20）；规范：ISO C++20 [util.smartptr.shared.create]；提案 P1969R0 / P1970R2
- **为什么引入**：`make_shared` 一次分配（对象+控制块同块）省一次堆开销；C++20 加 `make_shared<int[]>(n)` 数组重载（P1969R0，值初始化）与 `make_shared_for_overwrite`（P1970R2，默认初始化，「写前不读」的高效缓冲）。
- **用例**（`case.cpp`）：标量/数组/值初始化 `make_shared`、`shared_ptr<int[]>` 数组重载、`make_shared_for_overwrite<int>()` 与 `make_shared_for_overwrite<int[]>(2)`、`use_count()==1`、类型 `shared_ptr<int[]>`。
- **实测**：case.cpp 三方 cc=0 run=0 md5 2102b32b103332a75d75b5ca436f9a0c 一致（`5 1 3 7 use=1|ow=9 4 5 type=1|`）。
- **备注**：FTM：`__cpp_lib_shared_ptr_arrays`（gcc/clang 201707L，ftlc 未定义）→ 归 **known #701**，不重报（探针走 stderr `arr_ftm=none`，stdout md5 三方同）。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
