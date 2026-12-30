#include <numbers>
#include <cstdio>
int main(){ printf("%d\n", (int)std::is_same_v<decltype(std::numbers::pi_v<int>), int>); }
