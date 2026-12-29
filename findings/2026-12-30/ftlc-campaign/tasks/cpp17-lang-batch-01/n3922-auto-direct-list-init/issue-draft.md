# issue-draft — N3922: `auto x{1,2}` 在 `-std=c++17` 下被静默接受（应 ill-formed）

状态：**草案**（HP 复核后才提 issue）

## Version
ftlc 0.5.5 (x64-linux) — sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7（HEAD 04df8fc49ed8）

## Command
```
FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++17 -O0 min.cpp -o a.out
```

## Source (min.cpp)
```cpp
int main(){ auto x{1,2}; return (int)x.size() - 2; }
```

## Expected
Ill-formed since C++17 (N3922, [diff.cpp14.dcl.dcl] p2: `auto x2{1,2}; // was std::initializer_list<int>, now ill-formed`; [dcl.type.auto.deduct] requires the braced-init-list initializer of an `auto` variable to consist of a single element).
- gcc 16.2.0: `error: direct-list-initialization of 'auto' requires exactly one element [-fpermissive]` (cc=1)
- clang 23.1.7: `error: initializer for variable 'x' with type 'auto' contains multiple expressions` (cc=1)
- Both also reject under `-std=c++23`.

## Got
`cc=0`, runs and exits 0. In ftlc, `decltype(x)` is `std::initializer_list<int>` (verified by `static_assert(std::is_same<decltype(x), std::initializer_list<int>>::value)`), i.e. the C++14 behavior, under both `-std=c++17` and `-std=c++23`.

## Root cause / note
ftlc 的 `-std=` 不切换语言版本（`__cplusplus` 恒为 202302L），这是 issue #16 里 jrysana 声明 by design 的一点。但本条与版本无关：**C++23 同样禁止 `auto x{1,2}`**，所以这不是"按 C++23 编译"能解释的，而是 fltc 的 auto 直接列表初始化规则仍停在 C++14（N3922 未实现）。
（`auto x{1}` 推断为 int 在三种编译器都一致通过 —— 正例不在本 issue。）

## 查重记录（GitHub Search API, repo:rysana-os/ftlc，2026-12-30 本机实测）
| 关键词 | total | 命中 |
|---|---|---|
| `N3922` | 0 | — |
| `direct-list-initialization auto` | 0 | — |
| `auto initializer_list` | 4 | #265/#267 (closed, `auto t = {a,a}` const init_list)、#219 (closed, `auto a{x}` 跳过 initializer_list 构造)、#366 (closed) —— 都是 `T{a,b}`/`= {..}` 路径，不覆盖 `auto x{1,2}` 多元素 |
| `braced-init-list auto` | 0 | — |

## 标准引用
- 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/diff.cpp14.dcl.dcl.html` [diff.cpp14.dcl.dcl] p2 原文示例。
- 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/dcl.spec.auto.html` / `dcl.type.auto.deduct.html`。
- cppreference 镜像 `language/auto.html`、`language/direct_initialization.html`（DR11）。
