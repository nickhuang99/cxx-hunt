template <class T> struct S { using type = int; };
template <class T> int g() { S<T>::type x = 3; return x; }
int main() { return g<int>(); }
