struct S { template<class Self> auto f(this Self&& self){ return 1; } };
int main(){ S s; const S cs; return s.f()+cs.f()==2?0:1; }
