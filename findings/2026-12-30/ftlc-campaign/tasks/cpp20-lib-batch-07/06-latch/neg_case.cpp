// counterexample: latch has no release(); wait() returns void, cannot yield a bool
#include <latch>
int main() { std::latch l(1); bool ok = l.wait(); return (int)ok; }
