import itertools, os, textwrap
OUT="gen"
os.makedirs(OUT, exist_ok=True)
# 探针维度：lambda 出现的位置 × 模板语境 × 是否依赖
lambda_forms = {
 "L_decl":      ("decltype([]{})",            "decltype(+[]{})"),
 "L_plus":      ("decltype(+[]{})",           "decltype(+[]{})"),
 "L_capture":   ("decltype([x=1]{})",         "decltype([x=1]{})"),
 "L_generic":   ("decltype([](auto){})",      "decltype([](auto){})"),
 "L_ret":       ("decltype([]()->int{return 0;})", "decltype([]()->int{return 0;})"),
}
# 语境：模板实参位置
contexts = {}

contexts["param_byval"] = """template<class T> struct S{{}};
template<class T> void f({L} x){{}}
template<> void f<{L2}>({L2} x){{}}
int main(){{}}"""

contexts["param_byref"] = """template<class T> void f(const {L}& x){{}}
template<> void f<{L2}>(const {L2}& x){{}}
int main(){{}}"""

contexts["param_array"] = """template<class T> void f(const T[N]){{}}
template<unsigned N> void f(const {L2}[N]){{}}
int main(){{}}"""

contexts["cast_target"] = """template<class T> void f(T t){{}}
template<> void f<{L2}>({L2} t){{}}
int main(){{}}"""

contexts["static_cast"]= """template<class T> void g({{}});
template<class T> struct X {{
  X(T t) {{ static_cast<{L}>(t); }}
}};
int main(){{}}"""

contexts["typedef_alias"]="""template<class T> using A = {L};
template<class T> void f(A<T>){{}}
int main(){{}}"""

contexts["default_arg"] = """template<class T = {L}> struct D {{ static constexpr int v=1; }};
int main(){{ return D<>::v - 1; }}"""

contexts["nttp_type"] = """template<class T, {L}> struct E {{}};
int main(){{}}"""

contexts["member_outofline"]="""template<class T> struct A {{ void foo(const T){{}} }};
template<> void A<{L2}>::foo(const {L2}){{}}
int main(){{}}"""

contexts["require_clause"]="""template<class T> concept C = requires {{ typename T; }};
template<class T> void f(T) requires C<{L}> {{}}
int main(){{}}"""

contexts["trailing_ret"]="""template<class T> auto f(T) -> {L};
template<class T> auto f(T) -> {L} {{ return {{}}; }}
int main(){{}}"""

contexts["constraint_partial"]="""template<class T> struct P {{ static constexpr int v=0; }};
template<class T> struct P<P<T>> {{ static constexpr int v=1; }};
int main(){{}}"""

n=0
for cname, tpl in contexts.items():
    for lname, (L,L2) in lambda_forms.items():
        try:
            src = tpl.format(L=L, L2=L2)
        except (KeyError, IndexError):
            continue
        n+=1
        with open(f"{OUT}/g_{cname}_{lname}.C","w") as fh:
            fh.write(src+"\n")
print("generated", n, "probes")
