// repro_atomic_nontrivial.cpp
#include <atomic>
struct S { int x; S() : x(0) {} ~S() {} };
int main(){ std::atomic<S> a; return 0; }
