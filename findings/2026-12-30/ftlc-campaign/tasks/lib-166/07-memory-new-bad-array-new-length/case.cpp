#include <new>
#include <cstdio>
int main() {
    try { throw std::bad_array_new_length(); }
    catch (const std::bad_alloc& e) { std::printf("caught=%d\n", (int)(e.what() != 0)); }
    return 0;
}
