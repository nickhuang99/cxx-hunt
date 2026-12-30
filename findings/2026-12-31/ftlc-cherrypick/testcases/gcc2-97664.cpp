#include <memory>

struct Foo {
    mutable int n = 0;
};

union U {
    Foo foo;
    constexpr U() {}
};

struct cvector {
    U storage[1];
    constexpr cvector() {
        std::construct_at(&storage[0].foo);
    }
    constexpr ~cvector() {
        std::destroy_at(&storage[0].foo);
    }
};

constexpr cvector v;
