#include <exception>
#include <cstdio>
struct MyErr : std::nested_exception { };
int main() {
    MyErr e;
    printf("null=%d\n", (int)(e.nested_ptr() == std::exception_ptr()));
    try { try { throw 5; } catch (...) { std::throw_with_nested(MyErr()); } }
    catch (const std::nested_exception& n) { printf("has=%d\n", (int)(n.nested_ptr() != std::exception_ptr())); }
    return 0;
}
