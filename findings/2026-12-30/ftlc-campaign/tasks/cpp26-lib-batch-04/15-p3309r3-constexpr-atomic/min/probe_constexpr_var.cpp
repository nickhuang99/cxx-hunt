#include <atomic>
constexpr int f() { std::atomic<int> a{1}; a.store(2); return a.load(); }
constexpr int r = f();
int main() { return r; }
