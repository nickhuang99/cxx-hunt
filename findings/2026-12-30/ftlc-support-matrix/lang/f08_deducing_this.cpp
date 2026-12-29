struct S { template<class Self> int f(this Self&& self){ return 42; } };
int main(){ S s; return s.f()==42?0:1; }
