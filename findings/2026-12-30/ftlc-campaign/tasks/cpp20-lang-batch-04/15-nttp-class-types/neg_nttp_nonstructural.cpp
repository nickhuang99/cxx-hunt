struct NS { int v; NS(int a):v(a){} };  // non-literal? it's literal actually; use private member
struct P { private: int v; public: constexpr P(int a):v(a){} };
template<P p> struct T { int x; };
int main(){ T<P(1)> t; (void)t; return 0; }
