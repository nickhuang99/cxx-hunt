// min repro (DIFF 13-file-time-type): std::chrono::is_clock is a C++20 library feature ([time.traits.is.clock],
// header <chrono>, defined since C++20). Under -std=c++17 gcc 16.2.0 and clang 23.1.7 reject it; ftlc 0.5.5 accepts it.
#include <chrono>
static_assert(std::chrono::is_clock<std::chrono::system_clock>::value, "system_clock is a clock");
int main(){ return 0; }
