#include <cstdint>
struct Base { int num=0; };
struct KeyBase : Base { enum Type : int32_t { A=0 }; };
template<class F, class B> struct WithEnum : B {
  WithEnum(const typename B::Type& e) { B::num=(int32_t)e; }
  WithEnum(int32_t n=0) { B::num=n; }
};
template<class F, class B> struct StaticWithEnum : WithEnum<F,B> { using WithEnum<F,B>::WithEnum; };
struct Key : StaticWithEnum<Key, KeyBase> { using StaticWithEnum<Key, KeyBase>::StaticWithEnum; };
struct RS {
    int data[8] = {};
    int& operator[](Key i) { return data[i.num]; }
    int operator[](Key i) const { return data[i.num]; }
};
int main() { const RS r{}; int t=2; return r[t]; }
