#include <functional>
#include <cstdio>
int main(){ std::printf("%d\n", (int)noexcept(std::plus<int>{}(1,2))); }
