// lambda capture in default argument of member function
struct S { int v=1; int f(int x = [this]{return v;}()){ return x; } };
int main(){ S s; return s.f(); }
