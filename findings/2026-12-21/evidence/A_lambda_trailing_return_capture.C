// Reproducer A: nested lambda in a lambda's trailing-return-type (issue #254375)
int main(){
    auto f = [](int x) -> decltype([x]{ return x; }()) { return x; };
    return f(1);
}
