# 08-tuple-size — std::tuple_size — 支持

**Feature**: std::tuple_size
**cppreference page**: container/array/tuple size + utility/tuple/tuple_size
**Standard**: N3337 20.4.2.6
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
编译期取 tuple/array/pair 元素个数，用于定长容器与 template 循环。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（utility/tuple_size、container/array/tuple_size）
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 用例与结果
case.cpp：6 个 static_assert（tuple/array/pair/空 tuple/const tuple/空 array）+ tuple_size<decltype(t)>::value；三方编译 rc=0、运行 rc=0、stdout md5=6ead125cef73 逐字节一致。
越界 tuple_element 负例放在 07-tuple-element/neg2_array_oob.cpp（属 tuple_element，不属 tuple_size）。

**Verdict: 支持**
