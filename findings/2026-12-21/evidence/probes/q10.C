// explicit specialization of member template inside class (P?)
struct A { template<class T> void f(T){} };
template<> inline void A::f<int>(int){}
int main(){}
