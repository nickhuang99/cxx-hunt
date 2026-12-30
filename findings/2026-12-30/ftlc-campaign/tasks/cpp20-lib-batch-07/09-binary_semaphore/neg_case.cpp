// counterexample: binary_semaphore is not a distinct type you can pass by wrong template arg
#include <semaphore>
int main() { std::binary_semaphore b(2); static_assert(std::is_same_v<std::binary_semaphore, std::counting_semaphore<2>>); return 0; }
