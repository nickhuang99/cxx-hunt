// counterexample: thread::id has no (int,int) constructor
#include <thread>
int main() { std::thread::id a(1, 2); (void)a; return 0; }
