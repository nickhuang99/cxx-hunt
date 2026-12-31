#include <chrono>
#include <cstdio>
int main() {
    typedef std::chrono::steady_clock C;
    std::printf("steady=%d is_rep_int=%d no_throw=%d\n", (int)C::is_steady,
                (int)std::is_same<C::rep, long long>::value || (int)std::is_same<C::rep, long>::value,
                (int)noexcept(C::now()));
    return 0;
}
