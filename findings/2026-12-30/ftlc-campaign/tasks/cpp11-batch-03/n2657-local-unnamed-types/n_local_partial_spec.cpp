template<class T> struct A { static const int v = 0; };
template<class T> struct A<T*> { static const int v = 1; };
int main(){ struct L{}; return A<L*>::v - 1; }
