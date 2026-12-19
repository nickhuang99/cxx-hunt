template<class T> auto h(T t) -> decltype([t]{ return t; }()) { return t; }
int main(){ return h(1)-1; }
