// counterexample: std::thread is not copyable
#include <thread>
int main() { std::thread a([]{}); std::thread b = a; return 0; }
