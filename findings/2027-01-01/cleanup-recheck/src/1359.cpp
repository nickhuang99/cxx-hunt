#include <atomic>
int main() { std::atomic<const int> a; (void)a; }
