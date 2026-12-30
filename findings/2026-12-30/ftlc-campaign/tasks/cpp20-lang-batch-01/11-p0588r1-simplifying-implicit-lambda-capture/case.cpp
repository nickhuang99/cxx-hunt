// P0588R1 Simplifying implicit lambda capture (DR11, ISO C++20 [expr.prim.lambda.capture])
#include <cstdio>
#include <typeinfo>
void f(int, const int (&)[2] = {}) { }   // #1
void f(const int&, const int (&)[1]) { }  // #2
struct NoncopyableLiteralType {
    constexpr explicit NoncopyableLiteralType(int n) : n_(n) {}
    NoncopyableLiteralType(const NoncopyableLiteralType&) = delete;
    int n_;
};
void test() {
    const int x = 17;
    auto l0 = [] { f(x); } ;              // OK: calls #1, does not capture x
    auto l1 = [=] { f(x); } ;             // OK: captures x (since P0588R1) and calls #1
    std::printf("l0/l1 ok\n");
    (void)l0; (void)l1;
}
int main() {
    test();
    const int y = 5;
    auto g = [=] { return typeid(y).name()[0]; };  // typeid operand: implicit capture (P0588R1)
    std::printf("g=%d\n", (int)(g() != 0));
    auto h = [=] { return noexcept(y + 1); };       // noexcept operand: implicit capture
    std::printf("h=%d\n", (int)h());
    return 0;
}
