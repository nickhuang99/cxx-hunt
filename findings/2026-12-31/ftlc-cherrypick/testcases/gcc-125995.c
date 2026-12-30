#include <stdint.h>
#include <stdio.h>
#include <string.h>

struct Foo {
    uint8_t baz;
    uint8_t qux;
};

struct Bar {
    struct Foo foo;
};

static constexpr struct Bar b = {
    .foo = {
        .baz = 1
    }
};

static void unused() {
    struct Foo f = b.foo;
}

int main() {
    uint8_t a = 1;
    int diff = memcmp(&b.foo.baz, &a, 1);
    printf("%d\n", diff);
    return 0;
}
