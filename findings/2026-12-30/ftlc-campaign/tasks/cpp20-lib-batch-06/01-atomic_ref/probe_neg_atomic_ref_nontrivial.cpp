#include <atomic>
struct NC { NC() {} NC(const NC&) {} int x = 0; };
int main(){ NC n; std::atomic_ref<NC> r(n); return 0; }
