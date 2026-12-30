#include <atomic>
int main() { int x = 0; std::atomic_ref<int> r(x); void* p = r.address(); (void)p; }
