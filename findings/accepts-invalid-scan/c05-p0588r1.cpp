// P0588R1 DR11 simplifying implicit lambda capture ; clang official: No
template<class T> auto f(T t){ return [=]{ return t; }; }
int main(){ auto g=f(1); return g(); }
