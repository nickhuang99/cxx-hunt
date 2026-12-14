template<class T> struct Base { Base(T){} };
template<class T> struct Der : Base<T> { using Base<T>::Base; };
int main(){ Der d{42}; (void)d; }   // P2582R1 CTAD from inherited ctor; Clang official "No"
