template<class... Ts> struct A { friend Ts...; };
struct B {};
A<B> a;
int main(){}
