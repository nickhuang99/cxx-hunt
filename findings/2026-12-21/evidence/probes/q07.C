// template<class T> requires requires { ... } with lambda capture in requirement
template<class T> concept C = requires(T t){ { [t]{ return t; }() } -> int; };
struct S { int operator? };
int main(){}
