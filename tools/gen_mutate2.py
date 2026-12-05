import os, json, itertools
OUT="cases2"; os.makedirs(OUT, exist_ok=True)
for f in os.listdir(OUT): os.remove(os.path.join(OUT,f))

# A. lambda 派生类型基元（每个都是完整的 type-id，自带正确 cv）
A = {
 "ptr0"  : "decltype(+[]{})",
 "ptr1"  : "decltype(+[](int){})",
 "clo0"  : "decltype([]{})",
 "clop"  : "decltype([](int){})",
 "ptrm " : "decltype(+[](){})",
}
# B. 正确的 cv/ref 包装：把基元当一个整体，只在外部加一次
B = {
 "v_none": "",
 "v_c"   : "const",
 "v_v"   : "volatile",
 "v_cv"  : "const volatile",
}
man=[]
# 语境模板：{T} 是裸类型，{Q} 是限定词（可能为空）
def make(name, body):
    open(os.path.join(OUT,name+".C"),"w").write(body.rstrip()+"\n"); man.append(name)

for (an,at),(bn,bq) in itertools.product(A.items(), B.items()):
    T = at if not bq else f"{bq} {at}"
    # 1 模板实参特化
    make(f"{an}__tmplarg__{bn}",
      f"template<class X> struct S {{ int v=0; }};\ntemplate<class X> struct S<{T}> {{ int v=1; }};\nstatic_assert(S<{T}>::v==1,\"\");\nint main(){{}}")
    # 2 特化函数模板：参数类型 = const T（顶层 cv 在参数上会被剥，这是标准行为）
    make(f"{an}__fnparam__{bn}",
      f"template<class X> void f(X){{}}\ntemplate<> void f<{T}>({T}){{}}\nint main(){{}}")
    # 3 类外定义成员特化（PR102721 族）
    make(f"{an}__outofline__{bn}",
      f"template<class X> struct A {{ void g(X){{}} }};\ntemplate<> void A<{T}>::g({T}){{}}\nint main(){{}}")
    # 4 类外定义 + const 参数
    make(f"{an}__outofline_cp__{bn}",
      f"template<class X> struct A {{ void g(const X){{}} }};\ntemplate<> void A<{T}>::g(const {T}){{}}\nint main(){{}}")
    # 5 静态数据成员
    make(f"{an}__statmember__{bn}",
      f"template<class X> struct A {{ static X v; }};\ntemplate<> {T} A<{T}>::v{{}};\nint main(){{}}")
    # 6 模板默认实参
    make(f"{an}__defaultarg__{bn}",
      f"template<class X = {T}> struct D {{}};\nint main(){{ D<> d; }}")
    # 7 基类
    make(f"{an}__baseclass__{bn}",
      f"template<class X> struct Bp {{}};\nstruct D : Bp<{T}> {{}};\nint main(){{}}")
    # 8 类型同一性
    make(f"{an}__identity__{bn}",
      f"template<class X> struct Eq {{ static constexpr bool v=false; }};\ntemplate<class X> struct Eq<X,X> {{ static constexpr bool v=true; }};\nstatic_assert(Eq<{T},{T}>::v,\"\");\nint main(){{}}")
    # 9 尾置返回类型
    make(f"{an}__trailing__{bn}",
      f"template<class X> auto f(X) -> {T} {{ return {{}}; }}\nint main(){{}}")
    # 10 别名模板还原
    make(f"{an}__aliastmpl__{bn}",
      f"template<class X> using Al = X;\ntemplate<class X> struct S {{ int v=0; }};\ntemplate<> struct S<{T}> {{ int v=1; }};\nstatic_assert(S<Al<{T}>>::v==1,\"\");\nint main(){{}}")

json.dump(man, open("manifest2.json","w"))
print("generated", len(man))
