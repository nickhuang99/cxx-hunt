# bible-notes 2027-01-02 — 7 条新 C++23 缺陷的源码级判据（L1/L2/L3）

今日主题：把 #2485–#2491、#2493 八条真缺陷的「为什么是 defect 而不是实现自由」落到官方条文 + 本机 libstdc++/ftlc 对照。

## L1｜官方文档/源码精读（≥20 处，全部本机实测字节）

本地 cppreference 2026-12-02 镜像（/mnt/sda3/diabloforum/cxx-2026-12-02/）：
1. `span.objectrep.html`（7565B）— [span.objectrep]/1：「Constraints: `is_volatile_v<ElementType>` is `false`」/3 as_writable_bytes：`is_const_v` false AND `is_volatile_v` false。→ #2485 判据。
2. `span.cons.html`（46920B）— [span.cons]/3、/10 等构造函数；`integral_constant` 作 count 的导出（#2485 相关边界）。
3. `optional.ctor.html`（39894B）— [optional.ctor]/17 `optional(in_place_t, initializer_list<U> il, Args&&... args)`：nota bene cppreference 2026-12 版此处**没有**写 noexcept（见 L3 第 8 条的特别说明）；/10 `optional(U&& v)` 的 `U = remove_cv_t<T>`（LWG 3886 的行为）。
4. `optional.html`（414257B）— 总览页，`remove_cv_t` 转换构造族的入口。
5. `util.smartptr.shared.const.html`（40398B）— [util.smartptr.shared.const]/6 起的 `shared_ptr(Y* p, D d)` 约束（`is_move_constructible_v<D>`）。
6. `util.smartptr.shared.assign.html`（10680B）— [util.smartptr.shared.assign]/1 的 Note 1：`shared_ptr<void> q(p); q = p;` 明示两者都可以是 no-op，即模板赋值 `operator=(const shared_ptr<Y>&)` 必须接受同类型 Y=void。→ #2488 判据（DR 541）。
7. `util.smartptr.shared.html`（212856B）— [util.smartptr.shared] 总览、`shared_ptr` 构造与析构调用 deleter 的语义。
8. `func.bind.partial.html`（25104B）— [func.bind.partial]/4：`bind_front` 返回 perfect forwarding call wrapper，call pattern 为 `invoke(fd, bound_args..., call_args...)`；/1.1–1.6 定义（g、FD、fd、BoundArgs、bound_args、call_args）。→ #2490 判据：wrapper 的 operator() 只在 INVOKE 合法时参与重载。
9. `func.bind.isbind.html`（4706B）— [func.bind.isbind]/2：「base characteristic of `true_type` if `T` is a type returned from `bind`...」、cv 限定同型（gcc 的实现把 `_Bind` / `const _Bind` / `volatile _Bind` / `const volatile _Bind` 四个特化都写了）。→ #2491 判据。
10. `func.bind.html`（16…B）、`func.bind.bind.html`、`func.bind.general.html`、`func.bind.place.html`、`func.bind.isplace.html` — bind 家族同读。
11. `functional.syn.html` — `is_bind_expression` 在头文件中的声明位置。

本机 libstdc++ 16.2.0 头文件（/mnt/sda1/gccdev/gcc-16.2.0/libstdc++-v3/include/，逐行）：
12. `std/span:505-530` — `as_bytes` 的 `requires (!is_volatile_v<_Type>)`（注明 _GLIBCXX_RESOLVE_LIB_DEFECTS **4243**：「as_bytes/as_writable_bytes is broken with span<volatile T>」）；`as_writable_bytes` 的 `requires (!is_const_v<_Type> && !is_volatile_v<_Type>)`。→ #2485 的 gcc 侧证据（DR 4243）。
13. `std/span:181-188` — `template<contiguous_iterator _It> span(_It __first, size_type __count) noexcept`（#2489 的 noexcept 来源）。
14. `std/span:191-198` — `span(_It __first, _End __last) noexcept(noexcept(__last - __first))`（iterator-pair 形式也 noexcept）。
15. `std/span:465-505` — 推导指南：`__integral_constant_like` 概念及 `__maybe_static_ext<_End>`（2026-12 版的 integral-constant-like 探测）。
16. `std/optional:505-540`、`700-760` — `_Optional_base` 三个特化里的 `in_place_t + initializer_list` ctor：**都没有 noexcept**（对照 `optional:941-952` 与 `1030-1042` 的公开构造函数确实写了 `noexcept(is_nothrow_constructible_v<_Tp, initializer_list<_Up>&, _Args...>)`；内部 `_Base(...)` 却无 noexcept → 外层能透出、内层不透出）。
17. `std/optional:884-935` — `__not_self = __not_<is_same<optional, __remove_cvref_t<_Up>>>`（LWG 3886 家族约束）。
18. `bits/shared_ptr_base.h:565`、`:586-592` — `_Sp_counted_deleter::_M_dispose()` 调用 `_M_impl._M_del()(_M_impl._M_ptr)`：deleter 被按左值调用（→ #2487 的 lvalue `int*&` 必须可绑定）。
19. `bits/shared_ptr.h:417`、`:445`、`:855` — `shared_ptr::operator=(const shared_ptr<_Yp>&)` 模板存在（对照：shared_ptr<void> 的 `operator=<void>` 调用应匹配）。
20. `std/functional:860-890` — `is_bind_expression` 四个特化：`_Bind<_Signature>` / `const _Bind<_Signature>` / `volatile _Bind<_Signature>` / `const volatile _Bind<_Signature>` 全为 `true_type`。→ #2491 的 gcc 侧证据。
21. `std/functional:1008-1042` — `bind_front` / `bind_back` 的实现入口（`__cpp_lib_bind_front >= 202306L` 分支）。
22. `bits/stl_iterator.h:1337` — `__normal_iterator` 的 `operator-` 区域（今日 matrices 里 clang13-17 用 gcc16 头编译 c++20 时在这里报错 → 用系统 libstdc++ 11 头即可）。

其他实测事实（非 cppreference）：
23. `std/optional` 中 `in_place_t + initializer_list` 公开 ctor 是 `noexcept(is_nothrow_constructible_v<_Tp, initializer_list<_Up>&, _Args...>)`（`optional:949-953`），**标准现行条文 cppreference 镜像未写 noexcept** → 见 L3 §8 的更正。

## L2｜cppreference 条目（10 条）
1. `cpp/container/span/object_representation`（[span.objectrep]）
2. `cpp/container/span/span`（构造函数集合 [span.cons]）
3. `cpp/utility/optional/optional`（[optional.ctor]）
4. `cpp/memory/shared_ptr/shared_ptr`（[util.smartptr.shared.const]）
5. `cpp/memory/shared_ptr/operator=`（[util.smartptr.shared.assign]）
6. `cpp/memory/shared_ptr`（总览）
7. `cpp/utility/functional/bind_front`（[func.bind.partial]）
8. `cpp/utility/functional/is_bind_expression`（[func.bind.isbind]）
9. `cpp/utility/functional/bind`（func.bind.* 家族）
10. `cpp/utility/functional/function`（对照）

## L3｜今日 8 条 bug 判定（三层判据 + 本机实测）

共同三点：`-std=c++23 -O0`，ftlc 0.5.11（x64-linux official）vs g++ 16.2.0 vs clang++ 22.1.8（libstdc++ 16 头），godbolt 短链实测 200，发前 3 关键词 0 命中。

1. **#2485** as_bytes / as_writable_bytes 接受 `std::span<volatile int>` — ftlc rc=0，gcc/clang rc=1。
   判据：[span.objectrep]/1 & /3（is_volatile_v<ElementType> 必须 false）；gcc 实现 `std/span:509` 注明 DR 4243。godbolt cdEoYd9nY。
2. **#2486** `optional<const MoveOnly> o({0,0})` 被拒（no matching constructor）— ftlc 1 / gcc 0 / clang 0。
   判据：LWG 3886（[optional.ctor] converting ctor 的值型推导应去 cv；`__not_self` 用 remove_cvref）；libstdc++ testsuite `20_util/optional/cons/lwg3886.cc` 形状。godbolt MdYYGv1P8。
3. **#2487** `shared_ptr<int> p(new int, D())` 属 `void operator()(int*&) &` 被拒 — ftlc 1 / 0 / 0。
   判据：deleter 按左值调用（libstdc++ `bits/shared_ptr_base.h:590 _M_del()(_M_impl._M_ptr)`；[util.smartptr.shared] `d(p)` 的 p 是左值）；libstdc++ PR 79467 形状。godbolt vEqssqzKn。
4. **#2488** `shared_ptr<void>::operator=<void>(p)` 报 no matching member template — ftlc 1 / 0 / 0。
   判据：[util.smartptr.shared.assign]/1 Note 1 逐字给了 `shared_ptr<void> q(p); q = p;`（两者可为 no-op）；DR 541。godbolt YePxPfEa4。
5. **#2489** `is_nothrow_constructible_v<span<int>, int*, size_t>` 为 false — ftlc 1 / 0 / 0。
   判据：[span.cons] 各指针/迭代器构造均为 noexcept（libstdc++ `std/span:183` `noexcept`、`:195` `noexcept(noexcept(__last-__first))`）。godbolt qPTscq9db。
6. **#2490** 两个 `bind_front` 结果组成的 overload set 调 `o(a)` 报 ambiguous — ftlc 1 / 0 / 0。
   判据：[func.bind.partial]/4 perfect forwarding call wrapper（INVOKE 合法才参与）；apply_a(int,A) 与 apply_b(int,B) 无交集；libstdc++ PR 116038 形状。godbolt x8zq3h4KE。
7. **#2491** `is_bind_expression` 对 cv 限定 `bind` 结果为 false — ftlc 1 / 0 / 0。
   判据：[func.bind.isbind]/2「T is a type returned from bind」（cv 限定同型 true）；libstdc++ `std/functional:860-890` 四个特化。
   godbolt PG5b8K416。
8. **#2493** `optional<Y<true>>` 的 `in_place_t + initializer_list` 构造丢 noexcept（is_nothrow_constructible 为 false）— ftlc 1 / 0 / 0。
   **更正（本轮实测 cppreference 2026-12-02 镜像）**：该镜像的 [optional.ctor] 处未写 noexcept-specifier 表达式（P… 之前条文只说 Throws）；gcc 的实现 `std/optional:949-953` 仍按 [optional.ctor] 的 `noexcept(is_nothrow_constructible_v<_Tp, initializer_list<_Up>&, Args...>)` 写。同形非 initializer_list 形式（optional<Y<true>>, in_place_t, short）ftlc 判 true，**唯 initializer_list 重载丢** → 判据仍成立（诊断文案定位在 #2493 正文，若维护者引用 cppreference 旧版可补 gcc 源码行）。
   godbolt axxj1K3zW。

## L4｜方法学（今日学到并固化）
1. **最快定位「哪一条标准规则被违反」的路径**：先在 libstdc++ 源码里找 `_GLIBCXX_RESOLVE_LIB_DEFECTS` 注记（如 DR 4243 就在 `std/span:506`），再把该条在本地 cppreference 镜像对应页（`/mnt/sda3/diabloforum/cxx-2026-12-02/<clause>.html`）的「Constraints/Remarks」逐字取出来 —— 两步都有实测字节，成为 issue 的标准条文。
2. **clang 13–17 × gcc16 头 = 坏组合**：clang13-17 不认识 `-std=c++23`（只能是 c++20/…），且用 gcc16 头编 c++20 会在 `bits/stl_iterator.h:1337`（incomplete `__normal_iterator`）炸。跑例子矩阵时：旧 clang 用**系统 libstdc++ 11 头**（`$CC_LIB $CC_INC`），只有拿 gcc16 特性的用例才用 22.1.8 + gcc16 头；std 记 c++20/c++26 对应。
3. **C++26 特性（fetch_fmax/fmin P0493R5）只有 libstdc++ 16.2 有**（gcc11/12 与全部 clang 11-22 rc=1）→ 这类 cppref 例不能过「全矩阵」闸，只本地留档不进提交队列。
4. **旧 clang 标准写法**：`-std=c++23` 在 clang 13–17 是解析错误（rc=1 假失败）——矩阵脚本要按编译器映射标准名，否则误判。
5. **查重 API**：`GET /search/issues?q=repo:rysana-os/ftlc is:issue "<关键词>"`，每条候选 3 个关键词（英文短语 + 条款号 + 上游 PR 号）；今日 8 条全部 0 命中才发。
6. **提交间隔 ≥8s**（今日用 12s），每次 201 后立刻回读 issue 状态确认 open。

## L3 追加（02:1x CST，ftlc 0.5.11 重扫 libstdc++ testsuite 50 条 DIFF 的最小化结果）
9. **t9** `is_swappable_v<optional<C>>` 为 true（C 的 swap 被 delete）— ftlc 1 / gcc 0 / clang 0；[optional.specalg]/1 约束 `is_reference_v<T> || (is_move_constructible_v<T> && is_swappable_v<T>)`；libstdc++ `std/optional:2203-2207`（LWG 2748/2766 的 `= delete` 重载）。godbolt https://godbolt.org/z/joGY5jbEe
10. **t10** `is_swappable_v<variant<C>>` 为 true（同形）— [variant.specalg]/1；libstdc++ `std/variant:1398-1404` + `:1408-1411`。godbolt https://godbolt.org/z/djzedjszM
11. **t11** `unique_ptr<void>::operator*` 不 SFINAE（`noexcept(*declval<unique_ptr<void>&>())` 良构）— [unique.ptr.single.observers]/1「Constraints: `*declval<pointer>()` is a well-formed expression」；libstdc++ `bits/unique_ptr.h:455-464` 注释 LWG 4324。godbolt https://godbolt.org/z/1G8GeanMz
- **剔除 2 条假阳性（重要方法学）**：`bind_front` 的 noexcept（PR 97101）与 `optional::operator=(U&&)` conversion 的 noexcept 都是 libstdc++ 的 QoI 加强——cppreference 2026-12-02 镜像的 [func.bind.partial] / [optional.assign] **没有** noexcept 要求，所以 ftlc 缺它不算违背标准，不发 issue。教训：testsuite 的 static_assert 是「gcc 的实现期望」，未必是标准条文；每条先回条文再定。
