template<class T> struct Bad { using type = typename T::type; };
template<class U, class V> concept Big = sizeof(U) > 100;
template<class T> requires Big<T, typename Bad<T>::type> int f(T) { return 1; }
int f(...) { return 2; }
int x = f(0);
