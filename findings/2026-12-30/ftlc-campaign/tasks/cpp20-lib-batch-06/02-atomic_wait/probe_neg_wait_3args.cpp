#include <atomic>
int main(){ std::atomic<int> b{7}; std::atomic_wait(&b, 7, std::memory_order_relaxed); return 0; }
