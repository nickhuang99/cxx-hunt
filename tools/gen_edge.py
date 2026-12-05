import os, itertools, json
OUT="c"; os.makedirs(OUT, exist_ok=True)
for f in os.listdir(OUT): os.remove(os.path.join(OUT,f))
man=[]
def mk(n, body):
    open(os.path.join(OUT,n+".C"),"w").write(body.rstrip()+"\n"); man.append(n)

# ===== 家族 A: PR102624 —— decltype(lambda) 出现在函数参数（未求值语境） =====
# 变异轴: 参数形态 × 模板依赖 × 是否有默认实参 × 是否实例化
lambda_types = {
 "t_voidptr" : "decltype([]{}) (*s)",
 "t_arr"     : "decltype([]{}) (*s)[sizeof(T)]",
 "t_direct"  : "decltype([]{}) s",
 "t_refpt"   : "decltype([]{}) (*s)[3]",
 "t_nested"  : "decltype([]{}) (**s)[sizeof(T)]",
 "t_noarr"   : "decltype([]{}) (*s)[]",
}
for ln, lt in lambda_types.items():
    for dep in ["T","int"]:
        for dflt in ["= nullptr",""]:
            for inst in ["call","nocall"]:
                body = "template <class T> void spam(%s %s)\n{ }\nint main() {%s}\n" % (
                    lt.replace("T", dep), dflt,
                    " spam<int>(nullptr);" if inst=="call" else "")
                mk(f"A__{ln}__{dep}__{'d' if dflt else 'nd'}__{inst}", body)

# ===== 家族 B: PR99505 —— 调用不匹配 + lambda 类型作参数（诊断路径） =====
callargs = {
 "n0"  : "",
 "n1m" : "{}",
 "n1s" : "S{}",
 "n1i" : "0",
}
for ca, arg in callargs.items():
    mk(f"B__{ca}",
       "struct S { template <typename T> operator T() { return {}; } };\n"
       "int main() {\n  [] (decltype([]{})) {} (%s);\n}\n" % arg)
# 变体：参数类型不是 lambda
for nm, pt in {"pt_lambda":"decltype([]{})", "pt_int":"int", "pt_ptrt":"decltype([]{})*"}.items():
    mk(f"B__var__{nm}",
       "int main() {\n  [] (%s) {} ();\n}\n" % pt)

# ===== 家族 C: PR104255 —— 尾置返回类型里用函数参数（求值语境） =====
mk("C__minimal",
   "struct empty { };\nconstexpr int f(empty) { return 0; }\ntemplate<int> struct A { };\nauto g(empty e) -> A<f(e)>;\nint main(){}\n")
mk("C__uneval_ok",
   "struct empty { };\nconstexpr int f(empty) { return 0; }\ntemplate<int> struct A { };\nauto g(empty e) -> A<sizeof(e)>;\nint main(){}\n")
mk("C__requires_ok",
   "template<typename T>\nauto f(int n) requires (n>0);\nint main(){}\n")
mk("C__constexpr_param",
   "struct empty { };\nconstexpr int f(empty) { return 0; }\ntemplate<int> struct A { };\nauto g(empty e) -> A<f(decltype(e){})>;\nint main(){}\n")
# 边界：参数在 noexcept 说明符 / 概念 / 默认实参
mk("C__noexcept_spec",
   "struct E{};\nconstexpr bool p(E){return true;}\nauto g(E e) noexcept(p(e)) -> void;\nint main(){}\n")
mk("C__defaultarg",
   "struct E{};\nconstexpr int f(E){return 1;}\ntemplate<int> struct A{};\ntemplate<class T> void g(T t, int n = f(t)) {}\nint main(){}\n")
mk("C__concept_val",
   "struct E{};\nconstexpr int f(E){return 1;}\ntemplate<class T> concept C = requires(T t) { { f(t) } -> std::same_as<int>; };\nint main(){}\n")
# 边界：非类型模板参数 + 参数
mk("C__nttp_param",
   "struct E{};\nconstexpr int f(E){return 2;}\ntemplate<int N> struct A{};\ntemplate<class T> auto h(T t) -> A<f(t)>;\nint main(){}\n")
# 边界：成员函数
mk("C__member",
   "struct E{};\nconstexpr int f(E){return 3;}\ntemplate<int> struct A{};\nstruct W { auto m(E e) -> A<f(e)>; };\nint main(){}\n")
# 边界：lambda 参数
mk("C__lambdaparam",
   "struct E{};\nconstexpr int f(E){return 4;}\ntemplate<int> struct A{};\nvoid q(){ auto l = [](E e) -> A<f(e)> { return {}; }; }\nint main(){}\n")

json.dump(man, open("manifest_edge.json","w"))
print("generated", len(man))
