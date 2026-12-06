template<int N> using LN = decltype([]{}); 
template<class T> struct S {};
template<> struct S<LN<1>> {};
int main(){ S<LN<1>> s; }
