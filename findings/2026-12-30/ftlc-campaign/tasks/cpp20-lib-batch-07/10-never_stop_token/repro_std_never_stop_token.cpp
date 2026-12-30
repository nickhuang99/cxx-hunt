// repro: std::never_stop_token does not exist under -std=c++20 in any of the three tools
// (cppreference lists it as C++26, P2300R10). Used only to record the rejection evidence.
#include <stop_token>
int main() {
    std::never_stop_token t;
    (void)t;
    return 0;
}
