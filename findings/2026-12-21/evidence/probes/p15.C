// template deduction guide with default template argument
template<class T=int> struct B { T v; B(T x):v(x){} };
B b(3);
int main(){ return b.v; }
