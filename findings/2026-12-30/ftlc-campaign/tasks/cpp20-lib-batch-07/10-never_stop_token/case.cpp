// 10 std::never_stop_token (C++26 per cppreference file; listed as C++20 in this batch's feature list)
// cppreference: .../en/cpp/thread/never_stop_token.html
// Why: an unstoppable token type — stop_possible()/stop_requested() are always false, so
//      templates can accept a "this can never be cancelled" token without a branch.
#include <stop_token>
#include <type_traits>
#include <cstdio>

#ifdef __cpp_lib_never_stop_token
int main() {
    std::never_stop_token t;
    printf("probing=%d\n", 1);
    return 0;
}
#else
int main() {
    printf("macro_absent\n");
    return 0;
}
#endif
