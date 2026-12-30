// counterexample: swap(jthread, thread) — mismatched types, no such overload
#include <thread>
int main() { std::jthread j([]{}); std::thread t([]{}); swap(j, t); return 0; }
