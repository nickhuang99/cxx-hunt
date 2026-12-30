#include <atomic>
constexpr int f() { std::atomic<int> a{1}; a.store(2); return a.load(); }
static_assert(f() == 2);
int main() {}
