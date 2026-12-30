// minimal repro (front-end, distribution-independent): C++11 [dcl.init]/16 + [expr.type.conv]
// A declaration whose declarator-id is a qualified template-id typedef, direct-initialized
// with a functional cast of the same qualified-id type:  T x(Q::T(arg));
template<class T> struct S { typedef int T2; };
int main() {
    S<int>::T2 x(S<int>::T2(3));
    return x == 3 ? 0 : 1;
}
