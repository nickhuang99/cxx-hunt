// negative probe: C++17 scoped_lock has no owns_lock/try_lock (P0156R2 removed them) -> all three must reject
#include <mutex>
int main(){ std::mutex m; std::scoped_lock l(m); return l.owns_lock(); }
