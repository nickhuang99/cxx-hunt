#include <exception>
#include <cstdio>
struct MyErr : std::nested_exception { };
int main() {
    int outer = 0, inner = 0;
    try { try { throw 5; } catch (...) { std::throw_with_nested(MyErr()); } }
    catch (const MyErr& e) { outer = 1; try { std::rethrow_if_nested(e); } catch (int x) { inner = x; } }
    printf("outer=%d inner=%d\n", outer, inner);
    return 0;
}
