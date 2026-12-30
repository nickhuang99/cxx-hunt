#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{1}; volatile std::atomic<int>* va=&a; std::atomic_wait(va, 0); std::atomic_notify_one(va); std::atomic_notify_all(va); std::printf("vol_ok\n"); return 0; }
