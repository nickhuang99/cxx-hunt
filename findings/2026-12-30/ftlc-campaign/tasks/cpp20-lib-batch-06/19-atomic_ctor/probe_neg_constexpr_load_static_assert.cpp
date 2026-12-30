#include <atomic>
constexpr std::atomic<int> ai{};
static_assert(ai.load() == 0);   // atomic::load is NOT constexpr in C++20 -> gcc/clang reject
int main(){}
