template<class T> auto f(T t, int) -> decltype(t.nope()) { return 0; }
int main(){ return 0; }
