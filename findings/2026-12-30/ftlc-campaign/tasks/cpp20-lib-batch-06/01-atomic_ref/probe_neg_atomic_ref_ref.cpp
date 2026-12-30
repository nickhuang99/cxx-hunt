#include <atomic>
int main(){ int x = 0; std::atomic_ref<int&> r(x); return 0; }
