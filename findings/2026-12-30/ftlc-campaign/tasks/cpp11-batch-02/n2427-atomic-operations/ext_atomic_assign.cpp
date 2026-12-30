#include <atomic>
int main(){ std::atomic<int> a(1); a = 5; int v = a; return v; }
