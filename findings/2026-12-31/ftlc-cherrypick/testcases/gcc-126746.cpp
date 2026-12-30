#include <cstdio>

struct [[clang::trivial_abi]] A {
    A();
    ~A();
};

[[gnu::noinline]]
void consume(auto) {}

void use_A() { consume(A{}); }

int main() {
    use_A();
}

[[gnu::weak]]
A::~A(){
    puts("destroy");
}

[[gnu::weak]]
A::A(){
    puts("create");
}
