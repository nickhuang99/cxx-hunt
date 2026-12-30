#include <atomic>
constexpr std::atomic<int> ai{};
static_assert(ai.load() == 0);  // atomic::load is not constexpr in C++20
int main() {}
