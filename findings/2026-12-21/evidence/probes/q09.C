// lambda in default template argument
template<class F = decltype([]{ return 0; })> struct S { F f; };
S<> s{};
int main(){ return s.f(); }
