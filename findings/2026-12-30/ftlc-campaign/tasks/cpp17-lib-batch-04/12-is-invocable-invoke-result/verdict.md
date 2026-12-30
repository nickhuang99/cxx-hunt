# 12-is-invocable-invoke-result

## 判定

**支持**

## 为什么引入（why）

P0604R0 引入 std::is_invocable / is_invocable_r / invoke_result / invoke_result_t（C++17 命名，取代 is_callable 与 result_of），动机是统一 INVOKE 语义的编译期检测，与 std::invoke 对齐。

## 文档（本地 cppreference 镜像）

cppreference: types/is_invocable.html, utility/functional.html（CP root: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）

## 实测

case.cpp: is_invocable<F,int,int>=true / 单参=false / is_invocable_r 对返回类型 true+false / invoke_result<F,int,int>::type=int / 成员函数指针 is_invocable；probe_edge.cpp: is_invocable 数据成员指针、int 非 invocable、void 返回 is_invocable_r<void>=true 而 is_invocable_r<int>=false、invoke_result_t；std::invoke 运行输出 f=4 g=ok! mult=42 inv=12。三方 md5 15a49144ce9929dcce0afa70a7fd09b9 / 1e88f314b2e545f3011c2a0a4e633034 一致。FTM: __cpp_lib_is_invocable=201703L、__cpp_lib_invoke=201411L 三方一致。

## 环境

ftlc 0.5.5 (x64-linux, git 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++17 -O0；ftlc 带 FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX，HOME/TMPDIR 设入沙盒。
