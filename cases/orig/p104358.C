#include <type_traits>
template<typename T> using Lambda=decltype(+[](T){});
template<typename T> auto foo(T&&, Lambda<T>)->T;
static_assert(std::is_same_v<decltype(&foo<int>), int(*)(int&&, void(*)(int))>, "should be fn ptr");
int main(){}
