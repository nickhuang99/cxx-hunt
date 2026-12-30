#include <atomic>
constexpr std::atomic<int> ai{};
static_assert(ai.load() == 0);   // C++20: atomic::load is NOT constexpr (constexpr only since C++26/P3309?) 
int main(){ return ai.load(); }
