// negative probe: std::shared_timed_mutex is neither copyable nor movable
#include <shared_mutex>
int main() { std::shared_timed_mutex a; std::shared_timed_mutex b = static_cast<std::shared_timed_mutex&&>(a); (void)b; return 0; }
