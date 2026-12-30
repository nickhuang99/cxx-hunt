#include <mutex>
#include <cstdio>
int main(){ std::mutex m; std::lock_guard<std::mutex> g(m); printf("ok\n"); }
