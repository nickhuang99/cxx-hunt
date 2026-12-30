#include <cstdio>
#include <initializer_list>
// P2752R3: the backing array of a std::initializer_list may be placed in static storage
// when the initializer_list is used in static/thread_local storage or in a constant expression.
constexpr std::initializer_list<int> kglobal = {1, 2, 3};
const int* gptr() { static std::initializer_list<int> il = {10, 20, 30}; return il.begin(); }
int main() {
    const int* a = gptr();
    const int* b = gptr();
    std::initializer_list<int> local = {4, 5, 6};
    const int* c = local.begin();
    printf("%d %d %d %d same=%d %lu\n", a[0], a[2], c[2], kglobal.begin()[1], a == b ? 1 : 0, (unsigned long)kglobal.size());
    return 0;
}
