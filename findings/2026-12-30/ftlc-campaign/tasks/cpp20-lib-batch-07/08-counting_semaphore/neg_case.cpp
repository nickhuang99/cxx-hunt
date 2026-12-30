// counterexample: release(n) where n exceeds the template cap is not a compile error (runtime),
// so use a non-existent member to make the ill-formed shape explicit: semaphore has no signal()
#include <semaphore>
int main() { std::counting_semaphore<> s(0); s.signal(); return 0; }
