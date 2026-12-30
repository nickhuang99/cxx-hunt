# Issue draft — supplementary DIFF: static_cast of std::string member functions to pointer-to-member rejected by ftlc (`cannot convert '(lambda)'`)

**状态**：草稿（HP 复核后才提）。**查重**：2026-12-30 查 GitHub（rysana-os/ftlc）——`"cannot convert" lambda member` 只命中
#448/#305/#692（无关）；`std::string substr overload` 0 条。未见重复。
**版本**：ftlc 0.5.5 (x64-linux)，源码 HEAD 04df8fc49ed8。gcc 16.2.0 / clang 23.1.7 对照。
**类别**：front-end / 成员指针常量表达式（取标准库成员函数地址转 pointer-to-member）。不是 P2438R2 功能缺失本身
（`std::move(s).substr(...)` 直接调用 3 方一致，见 case.cpp），而是取地址这一支。

## 最小复现

`repro_ext_member_ptr_diff.cpp`（控制项：`std::string::append` 无 ref-qualifier）：

```cpp
#include <string>
#include <cstdio>
int main(){
  using S = std::string;
  using ASig = S& (S::*)(const char*);
  ASig ap = static_cast<ASig>(&S::append);
  S s; (s.*ap)("hi");
  std::printf("s=[%s]\n", s.c_str());
  return 0;
}
```

`repro_ext_substr_member_ptr.cpp`（P2438R2 新增的 `substr(...) &&` 重载）：

```cpp
#include <string>
#include <cstdio>
int main(){
  using S = std::string;
  using Sig = S (S::*)(S::size_type, S::size_type) &&;
  Sig p = static_cast<Sig>(&S::substr);
  S s = "abcdef";
  S r = (std::move(s).*p)(1, 3);
  std::printf("r=[%s]\n", r.c_str());
  return 0;
}
```

## 实测（-std=c++23 -O0）

| 编译器 | repro_ext_member_ptr_diff | repro_ext_substr_member_ptr |
|---|---|---|
| gcc 16.2.0 | cc=0 run `s=[hi]` | cc=0 run `r=[bcd]` |
| clang 23.1.7（gcc16 头） | cc=0 run `s=[hi]` | cc=0 run `r=[bcd]` |
| ftlc 0.5.5 | **cc=1** `error: cannot convert '(lambda)' to 'std::string& (std::string::*)(const char*)` | **cc=1** `error: cannot convert '(lambda)' to 'std::string (std::string::*)(long unsigned int, long unsigned int)'` |

另测 `&std::vector<int>::size`（`std::size_t (V::*)() const noexcept`）同样 cc=1 `cannot convert '(lambda)' to 'long unsigned int (std::vector<int>::*)() const noexcept'`
（gcc/clang cc=0）；用户自定义类 `&Y::get` 的 pointer-to-member 正常（pm9），`&std::pair::first` 数据成员指针正常（pm12）——
缺口在**标准库成员函数**取地址（内嵌库镜像里这些函数以 lambda/内建形式呈现）。
**期望**：与 gcc/clang 一致接受；这是 standard-conforming 的 pointer-to-member 用法。
