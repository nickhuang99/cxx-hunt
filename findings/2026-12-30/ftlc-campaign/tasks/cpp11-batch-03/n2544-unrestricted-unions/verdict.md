# n2544-unrestricted-unions — DIFF

**Feature**: Unrestricted unions — N2544 — ISO C++11 [class.union]/4 + C++11 [class.dtor]/5（union-like class 的 variant member 具非平凡析构 → 默认化析构 defined as deleted；本机 cxx-2026-12-02 草案对应 [class.dtor]/7.2.1 同义）
**Why introduced**: C++98 禁止 union 里放非平凡特殊成员函数（有构造/析构）的类成员（如 `std::string`）；C++11 解除禁止，改为「相应特殊成员函数默认被删除，由程序员显式定义」（[class.union]/4 Note 3）。
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/union.html`（"If a union contains a non-static data member with a non-trivial special member function ..., that function is deleted by default ... If a union contains a non-static data member with a non-trivial default constructor, the default constructor of the union is deleted by default unless ..."）；`/mnt/sda3/diabloforum/cxx-2026-12-02/class.union.general.html` 4 Note 3 与 Example 1（`union U { int i; float f; std::string s; };` "The default constructor and destructor of U are both trivial"）；`class.dtor.html` 7.2。

## 正例（case.cpp，穿透）
匿名 union 含 `A`、`B`、`std::string` 三种成员 + placement new + 显式析构（enum 标签）；带默认成员初始化器的匿名 union。
- 三方 cc=0 run=0，stdout 逐字节相同 md5 `c14f4a9560cf74fe6b003b90f2a839dd`：`a=1 / d=2.0 / s=hello / n=3`。
- `probe_trivial_union.cpp`（`union V{int i; double d;}` + `is_destructible`）三方 cc=0 一致。

## 负例 / 边界
- `neg_default_ctor_deleted.cpp` / `u_min2.cpp`（`union U { int i; std::string s; }; U u;`）：三方 cc=1 一致（默认构造被删——[class.union]/4，"If a union contains a non-static data member with a non-trivial default constructor, the default constructor of the union is deleted"）。ftlc 诊断 `call to deleted default constructor of 'U'`。
- `probe_is_destructible.cpp`（`static_assert(is_destructible<U>::value)`）：三方 cc=1 一致（该 static_assert 故意取反；正文见该文件）。
- **DIFF** `repro_union_deleted_dtor.cpp`（2 行最小复现）+ `repro2_union_deleted_dtor_init.cpp` + `e_uul_meminit.cpp`：
  `union U { int i; std::string s; };` 后 `U u;` / `U u = {1};` / `U() : i(3) {}` —— 成员含非平凡析构函数 `std::string`。
  - gcc 16.2.0 cc=1 `error: use of deleted function 'U::~U()'`（C++11 [class.dtor]/5：union-like class 有 variant member 带非平凡析构时默认化析构 deleted；cxx-2026-12-02 草案 [class.dtor]/7.2.1 同义）
  - clang 23.1.7 cc=1 `error: attempt to use a deleted function`
  - **ftlc 0.5.5 cc=0**，二进制可运行（run rc=3/1）
  - 同样在 `-std=c++17/20/23` 复现（四标准 gcc=clang=1、ftlc=0）。
- 剖析：cppreference 说「the default constructor and destructor of U are both trivial」—— 但 C++11 [class.dtor]/5 规定该默认化析构函数 **defined as deleted**（gcc/clang 按此拒绝 `U u;`）。ftlc 把 union 默认化析构函数当作「trivial 且可用」，未按 [class.dtor]/5 判 deleted。
- 源码线索：`src/front/sema_classes.cpp:3710` 只把 `sd->dtor_hidden |= (sd->is_union || f.variant) && !trivially_destructible(f.ty)` 当作「hidden」而非 deleted，`~` 析构调用路径（parse_decls.cpp:7798 一带只检查 default ctor deleted）未见对 implicit deleted dtor 的诊断。

## 判定：DIFF
unrestricted union 的正例（含非平凡成员 + placement new + 手动析构）三方一致；但「含 `std::string` 成员的 union 其默认析构被删」这条 [class.dtor]/5 规则 ftlc 未实现，非法程序 cc=0 → 候选 bug，见 `repro_union_deleted_dtor.cpp` / `issue-draft.md` / `dedup-search.txt`。
