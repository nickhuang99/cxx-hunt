// Negative: explicit aggregate CTAD still applies brace-narrowing rules [dcl.init.list]
template<class T, class U> struct P { T t; U u; };
int main(){ P<int,int> p{1, 2.5}; return p.t; }
