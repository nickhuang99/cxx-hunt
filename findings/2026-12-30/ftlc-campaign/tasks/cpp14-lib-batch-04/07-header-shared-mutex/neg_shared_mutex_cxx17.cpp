// negative probe: std::shared_mutex (the C++17 type) must not exist under -std=c++14
#include <shared_mutex>
int main() { std::shared_mutex m; m.lock(); m.unlock(); return 0; }
