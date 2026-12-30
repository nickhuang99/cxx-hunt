#include <exception>
#include <cstdlib>
#include <cstdio>
static void on_term() { std::printf("handler\n"); std::_Exit(0); }
int main() {
    std::terminate_handler old = std::set_terminate(on_term);
    std::printf("old_nonnull=%d cur=%d\n", (int)(old != 0), (int)(std::get_terminate() == on_term));
    std::terminate();
    return 0;
}
