// negative probe: std::shared_lock is move-only (copy ctor deleted)
#include <shared_mutex>
int main() { std::shared_timed_mutex m; std::shared_lock<std::shared_timed_mutex> a(m); auto b = a; (void)b; return 0; }
