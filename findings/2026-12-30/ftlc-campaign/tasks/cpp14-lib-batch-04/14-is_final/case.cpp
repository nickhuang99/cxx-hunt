// 14 std::is_final (LWG 2112, C++14): detects final classes
#include <type_traits>
#include <cstdio>

struct A {};
struct B : A {};
struct F final {};
union FU final {};
union U {};

template<class T> struct Wrap final {};

int main() {
    bool b1 = std::is_final<A>::value;
    bool b2 = std::is_final<F>::value;
    bool b3 = std::is_final<B>::value;
    bool b4 = std::is_final<int>::value;
    bool b5 = std::is_final<FU>::value;
    bool b6 = std::is_final<U>::value;
    bool b7 = std::is_final<Wrap<A>>::value;
    bool b8 = std::is_final<F&>::value;
    bool b9 = std::is_final<F*>::value;
    // cv-qualified final stays true
    bool b10 = std::is_final<const F>::value;
    bool b11 = std::is_final<const volatile F>::value;
    std::printf("%d%d%d%d%d%d%d%d%d%d%d\n", int(b1), int(b2), int(b3), int(b4), int(b5),
                int(b6), int(b7), int(b8), int(b9), int(b10), int(b11));
    return 0;
}
