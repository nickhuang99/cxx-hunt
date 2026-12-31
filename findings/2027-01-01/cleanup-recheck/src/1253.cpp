#include <functional>
#include <cstdio>
int main(){ std::printf("%d %d\n", (int)noexcept(std::plus<int>{}(1,2)), (int)noexcept(std::plus<void>{}(1,2))); }
