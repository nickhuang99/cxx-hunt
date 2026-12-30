template<class T> struct A { };
int main(){ struct L{}; using X = A<L>; X x; (void)x; return 0; }
