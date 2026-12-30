# 08-lwg2247-is_null_pointer — 支持

**feature**：DR11: std::is_null_pointer · **paper**：LWG2247
- **规范/为什么引入**：LWG2247（DR11，C++14）把 `std::is_null_pointer` 定义为 `is_same<remove_cv_t<T>, nullptr_t>`，与 `is_pointer<T>` 语义分开（`is_pointer<nullptr_t>` 为 false）。cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_null_pointer.html`。
- **用例**：`case.cpp`：`nullptr_t`、`const nullptr_t`、`volatile` cv 形态 → true；`int*`、`int`、数组、函数指针、成员指针、`void`、函数类型、可转 `nullptr_t` 的类 → false；并打印 FTM。
- **三方实测**：gcc/clang/ftlc 全 cc=0, run=0，md5 `86fc170419797da6d7e52921790622ce`（`ftm=201309L` 三方同）一致 → **支持**。
- **探针**：`q3`（`is_pointer<nullptr_t>=0`、`is_pointer<void*>=1`、`is_null_pointer<void*>=0`、`nulptr` cv 组合）三方一致 `82541292…`；`r5`（`void(*)()`、`int(int)`、`nullptr_t&&`、不完整类指针）三方 `10000` 一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`。
