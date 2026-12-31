#include <coroutine>
#include <cstdio>
int main(){ std::suspend_always s; std::printf("%d %d\n", (int)s.await_ready(), 0); }
