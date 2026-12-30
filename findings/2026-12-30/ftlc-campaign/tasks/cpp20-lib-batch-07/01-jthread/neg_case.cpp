// counterexample: std::jthread is neither copyable nor default-joinable-by-copy
#include <thread>
int main() { std::jthread a([]{}) ; std::jthread b = a; return 0; }
