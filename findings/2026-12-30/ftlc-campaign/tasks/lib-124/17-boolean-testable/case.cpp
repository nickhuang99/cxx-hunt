#include <concepts>
#include <cstdio>
template<class T> requires std::convertible_to<T, bool> int f(T v){ return (bool)v; }
int main(){ std::printf("%d %d\n", f(true), (int)std::convertible_to<bool, bool>); }
