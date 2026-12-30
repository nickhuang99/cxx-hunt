// counterexample: thread::id is not comparable with an arbitrary int
#include <thread>
int main() { std::thread::id id; return (int)(id == 0); }
