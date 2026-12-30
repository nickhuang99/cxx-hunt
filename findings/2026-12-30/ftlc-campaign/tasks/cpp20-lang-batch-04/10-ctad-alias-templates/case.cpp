// P1814R0 Class template argument deduction for alias templates (C++20)
#include <cstdio>
#include <vector>
template<class T> struct MyVec { T a; MyVec(T x) : a(x) {} };
template<class T> using AliasVec = MyVec<T>;
template<class T> struct Ptr { T* p; };
template<class T> using AliasPtr = Ptr<T>;
template<class T, class U> struct Pair { T t; U u; Pair(T a, U b) : t(a), u(b) {} };
template<class T> using AliasPair = Pair<T, int>;    // partially-specialised alias: deduce Pair<double,int>
int main() {
    AliasVec v(42);                 // deduce AliasVec<int> == MyVec<int>
    MyVec<int>& vr = v;
    int x = 7;
    AliasPtr p(&x);                 // deduce Ptr<int>
    AliasPair ap{1.5, 2};           // deduce Pair<double,int> through alias
    std::vector<int> vec = {1,2,3};
    printf("%d %d %d %.1f %zu\n", vr.a, *p.p, ap.u, ap.t, vec.size());
    return 0;
}
