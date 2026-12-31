#include <exception>
#include <cstdio>
void h1() { } void h2() { }
int main() {
    std::terminate_handler old = std::set_terminate(h1);
    std::terminate_handler cur = std::set_terminate(h2);
    std::set_terminate(old);
    printf("cur=%d %d\n", (int)(cur == h1), (int)(std::get_terminate() == old));
    return 0;
}
