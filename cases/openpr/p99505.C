// PR99505: ICE Segmentation fault when decltype lambda in parameter list
template<class T> struct A { void f(decltype(+[]{})); };
int main(){ A<int> a; return 0; }
