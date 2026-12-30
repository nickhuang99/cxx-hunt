// minimal repro: std::terminate used without including <exception> (only <coroutine>)
#include <coroutine>
void g() { std::terminate(); }
int main() { return 0; }
