# issue-draft — N4268: `-std=c++17` 下 `X<&arr[2]>`（子对象地址）被静默接受（C++17 应 ill-formed）

状态：**草案**（HP 复核后才提 issue）

## Version
ftlc 0.5.5 (x64-linux) — sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7（HEAD 04df8fc49ed8）

## Command
```
FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++17 -O0 neg_subobject.cpp -o a.out
```

## Source (neg_subobject.cpp / min.cpp)
```cpp
int arr[3] = {1,2,3};
template<const int* P> struct X { static int get(){ return *P; } };
int main(){ return X<&arr[2]>::get() == 3 ? 0 : 1; }
```

## Expected
Under `-std=c++17`, ill-formed: a template argument of pointer type must designate a complete object (array elements / subobjects are only allowed from C++20 on; [temp.arg.nontype]/6 in C++17 forbade them).
- gcc 16.2.0: `error: '& arr[2]' is not a valid template argument of type 'const int*' because 'arr[2]' is not a variable or function` (cc=1)
- clang 23.1.7: `error: non-type template argument refers to subobject '&arr[2]'` (cc=1)
- Both accept under `-std=c++20` / `-std=c++23` (measured: gcc=0 clang=0 at c++20/c++23).

## Got
`cc=0`, runs and exits 0, under `-std=c++17`, `-std=c++20` AND `-std=c++23` — ftlc ignores `-std` for this rule.

## Why it may be "by design"
同 issue #16（jrysana：FTLC compiles C++ as C++23 today）。C++20 放宽了子对象 NTTP。若 maintainer 认为 `-std=c++17` 不打算降级语义，可关闭；但据 #16 的先例，至少在文档里应明确 `-std=` 对语义无影响。**提请 HP 决定是否提交**。

## 查重记录（GitHub Search API, repo:rysana-os/ftlc，2026-12-30 本机实测）
| 关键词 | total | 命中 |
|---|---|---|
| `N4268` | 0 | — |
| `subobject template argument` | 1 | #122 (closed, `__PRETTY_FUNCTION__` subobject NTTP 打印 0) —— 无关 |
| `subobject template` / `non-type template parameter` | 当时 API 限流 403，未取得结果 → 需 HP 复核时补查 |

## 标准引用
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/template_parameters.html`：C++17 例块（`X<ai> xi;` 等）+ "(until C++17): In particular, this implies that string literals, addresses of array elements, and addresses of non-static members cannot be used as template arguments"。
- 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/temp.arg.nontype.html`（现行 C++23 规则 + 例 2）。
