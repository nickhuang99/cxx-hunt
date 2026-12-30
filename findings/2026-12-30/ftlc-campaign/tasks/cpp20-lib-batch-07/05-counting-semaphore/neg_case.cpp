// counterexample: counting_semaphore is not copyable
#include <semaphore>
int main() { std::counting_semaphore<2> a(1); auto b = a; return 0; }
