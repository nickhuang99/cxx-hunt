// P2582R1 CTAD from inherited constructors ; clang official: No
#include <type_traits>
template<class T> struct B { B(T){} };
template<class T> struct D : B<T> { using B<T>::B; };
D d(42);
int main(){}
