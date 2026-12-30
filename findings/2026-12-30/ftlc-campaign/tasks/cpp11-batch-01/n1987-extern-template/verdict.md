# N1987 — extern template（C++11）

## 判定
**支持** —— 三方一致（cc=0 run=0，md5 `8fc89a45ff51`，输出 `42 42`）。

## 为什么引入（[why]）
每个 TU 隐式实例化同一模板会重复生成代码、拖慢编译；`extern template` 声明该实例化在别处定义，抑制本 TU 的隐式实例化（[temp.explicit]）。

## 用例
- `case.cpp`：`extern template struct Box<int>;` + `template struct Box<int>;`（显式实例化定义）、函数模板 `extern template int add<int>(int,int);` + 定义；输出 `42 42`。

## 实测（-std=c++11 -O0）
gcc / clang / ftlc 均 cc=0 run=0 md5 8fc89a45ff51。
外围探针（多个 extern template 与模板定义同 TU）三方一致 `8 2.5`。

## 文献
- `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[temp.explicit]）；cppreference `11.html` N1987（gcc 3.3 / clang Yes）。
