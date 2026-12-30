// A: nested lambda in a lambda's trailing-return-type
int main(){
    auto f = [](int x) -> decltype([x]{ return x; }()) { return x; };
    return f(1);
}

// B: nested lambda in a function's trailing-return-type
auto g(int x) -> decltype([x]{ return x; }()) { return x; }
int main(){}
