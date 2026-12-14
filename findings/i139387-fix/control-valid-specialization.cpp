template<class T> void g(T t){}
template<> void g<int>(int t){}
int main(){ g(1); return 0; }
