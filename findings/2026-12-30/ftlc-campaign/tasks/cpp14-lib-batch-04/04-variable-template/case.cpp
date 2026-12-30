// 04 Variable template (C++14, N3651): templates for variables, namespace + member scope, explicit args
#include <cstdio>
#include <type_traits>

template<class T> constexpr T pi = T(3.1415926535897932385);
template<class T> constexpr T zero = T(0);          // zero for any type incl. pointer
template<class T> T counter = T(0);                 // non-const variable template has one instance per T

template<class T> struct Limits {
    static constexpr T max_value = T(100);          // static constexpr data member, ODR-used below
};
template<class T> constexpr T Limits<T>::max_value;

template<class T> struct Holder {
    template<class T2> static constexpr T2 conv = static_cast<T2>(sizeof(T));   // member variable template
};

int main() {
    constexpr double pd = pi<double>;
    constexpr float pf = pi<float>;
    constexpr int pdiff = int(pd) - int(pf);
    int* zp = zero<int*>;
    counter<int> += 5;
    counter<double> += 2.5;
    counter<int> += 1;
    constexpr int m = Limits<int>::max_value;
    constexpr long ml = Limits<long>::max_value;
    constexpr int c1 = Holder<int>::conv<long>;
    std::printf("pd=%.4f pf=%.4f diff=%d zp=%d ci=%d cd=%.1f max=%d/%ld conv=%d same_t=%d\n",
                pd, pf, pdiff, int(zp == nullptr), counter<int>, counter<double>, m, ml, c1,
                int(std::is_same<decltype(pi<double>), const double>::value));
    return 0;
}
