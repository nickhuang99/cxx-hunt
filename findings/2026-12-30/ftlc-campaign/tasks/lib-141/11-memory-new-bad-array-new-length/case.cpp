#include <new>
#include <cstdio>
#include <cstring>
#include <exception>
int main() {
    try { throw std::bad_array_new_length(); }
    catch (const std::bad_alloc&) { std::printf("caught_as_bad_alloc\n"); }
    std::printf("what_nonempty=%d sizeof_ge=%d\n", (int)(strlen(std::bad_array_new_length().what()) > 0),
        (int)(sizeof(std::bad_array_new_length) >= sizeof(std::bad_alloc)));
    return 0;
}
