auto g(int x) -> decltype([x]{ return x; }()) { return x; }
int main(){ return g(1)-1; }
