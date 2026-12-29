// P1847R4: Make declaration order layout mandated (C++23)
// Why: before C++23 compilers could reorder non-static data members with
// different access specifiers to save padding, so code with
// `struct { int a; private: int b; public: int c; }` could not rely on the
// offsets matching declaration order (and pointer arithmetic between members
// could reverse). C++23 mandates declaration order for all non-static data
// members.
#include <cstdio>
#include <cstddef>

struct S {
    char a;
private:
    int  b;
    short c;
public:
    double d;
    char e;

    // member function has access to private members: report offsets in decl order
    bool ordered() const {
        const char* base = reinterpret_cast<const char*>(this);
        std::ptrdiff_t oa = (const char*)&a - base;
        std::ptrdiff_t ob = (const char*)&b - base;
        std::ptrdiff_t oc = (const char*)&c - base;
        std::ptrdiff_t od = (const char*)&d - base;
        std::ptrdiff_t oe = (const char*)&e - base;
        std::printf("a=%td b=%td c=%td d=%td e=%td\n", oa, ob, oc, od, oe);
        return oa < ob && ob < oc && oc < od && od < oe;
    }
};

struct T { char x; int y; char z; };

int main() {
    S s{};
    bool so = s.ordered();
    T t{};
    bool to = (const char*)&t.x < (const char*)&t.y &&
              (const char*)&t.y < (const char*)&t.z;
    std::printf("ordered=%d t_ordered=%d sizeof(S)=%zu\n",
                (int)so, (int)to, sizeof(S));
    return so && to ? 0 : 1;
}
