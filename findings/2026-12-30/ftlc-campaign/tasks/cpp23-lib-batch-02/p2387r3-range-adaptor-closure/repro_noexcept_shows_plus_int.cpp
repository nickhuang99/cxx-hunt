// minimal repro: ftlc reports noexcept(std::plus<int>{}()) == true; gcc/clang == false.
// Root cause candidate: ftlc prelude's std::plus has no noexcept spec and ftlc's noexcept()
// treats an unspecified exception spec as noexcept(true) (see src/rt/prelude/utility.hpp:210).
#include <functional>
#include <cstdio>
int main(){ std::printf("%d %d\n", (int)noexcept(std::plus<int>{}(1,2)), (int)noexcept(std::plus<void>{}(1,2))); }
