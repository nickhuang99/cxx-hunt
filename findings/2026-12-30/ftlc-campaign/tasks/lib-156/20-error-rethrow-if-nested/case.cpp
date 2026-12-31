#include <exception>
#include <cstdio>
struct MyErr : std::nested_exception { };
int main() {
    int caught = 0;
    try { try { throw 5; } catch (...) { std::throw_with_nested(MyErr()); } }
    catch (const MyErr& e) { try { std::rethrow_if_nested(e); } catch (int x) { caught = x; } }
    MyErr plain;
    try { std::rethrow_if_nested(plain); } catch (...) { caught = -1; }
    printf("caught=%d\n", caught);
    return 0;
}
