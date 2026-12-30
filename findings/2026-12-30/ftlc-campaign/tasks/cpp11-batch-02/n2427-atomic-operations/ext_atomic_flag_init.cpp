#include <atomic>
std::atomic_flag f = ATOMIC_FLAG_INIT;
int main(){ f.clear(); return 0; }
