// P0138R2: Direct-list-initialization of enumerations (C++17)
// T{...} with one scalar v: allowed when the enum has a fixed underlying type U,
// v is implicitly convertible to U and the conversion v->U is non-narrowing.
#include <cstdio>

enum class E : unsigned char { A = 1, B = 2 };
enum F : int { F1 = 1, F2 = 255 };
enum class G : long { X = 5 };
enum NoFixed { N0, N1 };

int main() {
    E e1{2};               // direct-list-init: E(2)
    E e2 = E{1};
    F f1{255};
    G g1{5};
    unsigned char uc = 2;
    E e3{uc};              // same type as U, non-narrowing
    long lg = 5;
    G g2{lg};
    std::printf("%d %d %d %d %d %ld\n", (int)e1, (int)e2, (int)f1, (int)e3, (long)g1, (long)g2);
    std::printf("eq=%d\n", e1 == E::B);
    // E bad1{999};         // narrowing: 999 does not fit unsigned char
    // E bad2{3.5};         // narrowing: double->unsigned char
    // E bad3 = {2};        // copy-list-init is NOT covered by P0138R2
    // NoFixed n{1};        // no fixed underlying type: not covered
    return 0;
}
