import os, json, itertools
OUT="cases"; os.makedirs(OUT, exist_ok=True)
for f in os.listdir(OUT):
    os.remove(os.path.join(OUT,f))

# A. lambda 派生类型基元
A = {
 "ptr0"  : "decltype(+[]{})",        # void(*)()
 "ptr1"  : "decltype(+[](int){})",   # int(*)(int)
 "clo0"  : "decltype([]{})",         # closure
 "clop"  : "decltype([](int){})",    # closure with param
}
# B. cv/ref 包装
B = {
 "none": "%s", "c": "const %s", "v": "volatile %s",
 "cv": "const volatile %s", "p": "%s*", "r": "%s&", "rr": "%s&&",
}
# C. 语境
def ctx(kind, T, M):
    return {
    "tmplarg":      f"template<class X> struct S {{ int v=0; }};\ntemplate<class X> struct S<{T}> {{ int v=1; }};\nstatic_assert(S<{T}>::v==1,\"\");\nint main(){{}}",
    "fnparam":      f"template<class X> void f(X){{}}\nint main(){{ }}",
    "fnparam_c":    f"template<class X> void f(const X){{}}\ntemplate<> void f<{T}>(const {T}){{}}\nint main(){{}}",
    "outofline":    f"template<class X> struct A {{ void g(const X){{}} }};\ntemplate<> void A<{T}>::g(const {T}){{}}\nint main(){{}}",
    "outofline2":   f"template<class X> struct A {{ void g(const X); }};\ntemplate<> void A<{T}>::g(const {T}){{}}\nint main(){{}}",
    "rettype":      f"template<class X> {T} h(){{ return {{}}; }}\nint main(){{}}",
    "defaultarg":   f"template<class X = {T}> struct D {{}};\nint main(){{ D<> d; }}",
    "statmember":   f"template<class X> struct A {{ static const X v; }};\ntemplate<> const {T} A<{T}>::v{{}};\nint main(){{}}",
    "baseclass":    f"template<class X> struct Bp {{}};\nstruct D : Bp<{T}> {{}};\nint main(){{}}",
    "aliastmpl":    f"template<class X> using Al = X;\ntemplate<class X> struct S {{ int v=0; }};\ntemplate<class X> struct S<Al<X>> {{ int v=1; }};\nint main(){{}}",
    "requires":     f"template<class X> concept C = requires(X x) {{ sizeof(x); }};\nstatic_assert(C<{T}>);\nint main(){{}}",
    "noexcept":     f"template<class X> void f(const X) noexcept {{}}\ntemplate<> void f<{T}>(const {T}) noexcept {{}}\nint main(){{}}",
    "trailing":     f"template<class X> auto f(const X) -> int {{ return 0; }}\ntemplate<> auto f<{T}>(const {T}) -> int {{ return 0; }}\nint main(){{}}",
    "staticassert": f"template<class X> struct Eq {{ static constexpr bool v=false; }};\ntemplate<class X> struct Eq<X,X> {{ static constexpr bool v=true; }};\nstatic_assert(Eq<{T},{T}>::v,\"\");\nint main(){{}}",
    "ptrtomem":     f"template<class X> struct A {{ void g(){{}} }};\nvoid (A<{T}>::*pm)() = &A<{T}>::g;\nint main(){{}}",
    }
man=[]
for (an,at),(bn,bt),(cn) in itertools.product(A.items(), B.items(), [None]):
    T = bt % at
    for cn, body in ctx(cn,T,M=None).items():
        name=f"{an}__{cn}__{bn}"
        open(os.path.join(OUT,name+".C"),"w").write(body+"\n")
        man.append(name)
# 额外的 parser 专项变换（模板参数里 lambda 的嵌套/分解）
extra = {
"np_lambda_in_ptr":  "template<class X> struct S{int v=0;};\ntemplate<class X> struct S<decltype(+[]{})*> {int v=1;};\nstatic_assert(S<decltype(+[]{})*>::v==1,\"\");\nint main(){}",
"np_lambda_in_arr":  "template<class X> struct S{int v=0;};\ntemplate<class X> struct S<decltype(+[]{})[3]> {int v=1;};\nstatic_assert(S<decltype(+[]{})[3]>::v==1,\"\");\nint main(){}",
"np_lambda_in_fn2":  "template<class X> struct S{int v=0;};\ntemplate<class X> struct S<void(*)()> {int v=1;};\nstatic_assert(S<decltype(+[]{})>::v==1,\"\");\nint main(){}",
"np_alias_then_base":"template<class X> using L=decltype(+[]{});\ntemplate<class X> struct S{int v=0;};\ntemplate<class X> struct S<L<X>> {int v=1;};\nint main(){}",
"np_lambda_default_targ":"template<class X, class Y=decltype(+[]{})> struct S{int v=0;};\ntemplate<class X,class Y> struct S<X,S<Y>> {int v=1;};\nint main(){}",
"np_two_lambdas":    "template<class X> struct S{int v=0;};\ntemplate<class X> struct S<decltype([]{})> {int v=1;};\nstatic_assert(S<decltype([]{})>::v==1,\"\");\nint main(){}",
"np_lambda_uneval_ok":"template<class X> struct Eq{static constexpr bool v=false;};\ntemplate<class X> struct Eq<X,X>{static constexpr bool v=true;};\nstatic_assert(Eq<decltype(+[]{}),void(*)()>::v,\"\");\nint main(){}",
"np_lambda_scope":   "template<class X> struct Eq{static constexpr bool v=false;};\ntemplate<class X> struct Eq<X,X>{static constexpr bool v=true;};\ntemplate<class D> struct P{using In=decltype(+[]{});static constexpr bool s=Eq<In,decltype(+[]{})>::v;};\nstatic_assert(P<int>::s,\"\");\nint main(){}",
"np_volatile_lambda":"template<class X> struct S{int v=0;};\ntemplate<class X> struct S<volatile decltype(+[]{})> {int v=1;};\nstatic_assert(S<volatile decltype(+[]{})>::v==1,\"\");\nint main(){}",
"np_fnptr_cv":       "template<class X> struct S{int v=0;};\ntemplate<class X> struct S<void(*const)()> {int v=1;};\nstatic_assert(S<decltype(+[]{})>::v==1,\"\");\nint main(){}",
}
for k,v in extra.items():
    open(os.path.join(OUT,k+".C"),"w").write(v+"\n"); man.append(k)
json.dump(man, open("manifest.json","w"))
print("generated", len(man), "cases")
