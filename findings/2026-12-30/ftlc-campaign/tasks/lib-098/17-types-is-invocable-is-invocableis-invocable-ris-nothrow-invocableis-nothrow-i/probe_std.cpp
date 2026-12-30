#include <type_traits>
int f(int);
int main(){ return std::is_invocable<decltype(f), int>::value ? 0 : 1; }
