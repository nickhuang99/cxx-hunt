#include <new>
#include <cstdio>
#include <cstdlib>
void h() { std::abort(); }
int main() {
    std::new_handler old = std::set_new_handler(h);
    std::new_handler cur = std::get_new_handler();
    std::printf("cur_is_h=%d old_null=%d\n", (int)(cur == &h), (int)(old == 0));
    std::set_new_handler(old);
    return 0;
}
