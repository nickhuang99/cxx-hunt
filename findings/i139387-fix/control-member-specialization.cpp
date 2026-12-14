struct S { template<class T> void m(T){} };
template<> void S::m<int>(int){}
int main(){ S s; s.m(1); return 0; }
