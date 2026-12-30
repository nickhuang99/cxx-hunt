// negative probe: std::mutex is Lockable only; try_lock_for must not exist
#include <mutex>
#include <chrono>
int main() { std::mutex m; bool b = m.try_lock_for(std::chrono::seconds(1)); (void)b; return 0; }
