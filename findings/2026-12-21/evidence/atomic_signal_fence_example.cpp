// cppreference / w/cpp/atomic/atomic_signal_fence — Example (draft)
// Requirement: C++11 <atomic>
// Design purpose: a compiler barrier between the executing thread and signal handlers running on
// the same thread (it emits no hardware fence).
#include <atomic>
#include <iostream>

std::atomic<int> flag{0};
int data = 0;

int main()
{
    data = 42;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    flag.store(1, std::memory_order_relaxed);
    std::cout << "data = " << data << ", flag = " << flag.load() << '\n';
}
