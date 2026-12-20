// Reproducer B: nested lambda in a function's trailing-return-type (issue #254375)
auto g(int x) -> decltype([x]{ return x; }()) { return x; }
int main(){}
