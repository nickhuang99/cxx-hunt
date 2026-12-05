template<class F> struct W { F f; };
template<class T> void g(W<T>){}
int main(){ g(W{0}); return 0; }
