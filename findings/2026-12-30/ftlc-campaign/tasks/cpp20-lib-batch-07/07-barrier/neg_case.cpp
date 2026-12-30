// counterexample: barrier::wait() requires an arrival_token (0-arg wait() does not exist)
#include <barrier>
int main() { std::barrier<> b(2); b.wait(); return 0; }
