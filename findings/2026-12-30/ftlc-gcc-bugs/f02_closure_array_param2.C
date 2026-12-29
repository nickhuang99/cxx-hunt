template<class T> void f(decltype([]{}) (*s)[sizeof(T)] = nullptr) {}
int main(){ f<int>(); }
