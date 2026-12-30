// minimal repro
#include <execution>
#include <cstdio>
template <class S> concept is_sched = std::execution::scheduler<S>;
struct Never {};
int main(){ printf("never=%d\n", (int)is_sched<Never>); }
