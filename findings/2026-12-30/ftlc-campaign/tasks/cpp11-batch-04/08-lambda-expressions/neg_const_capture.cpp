// 08-lambda-expressions — NEGATIVE: a lambda's call operator is const by default,
// so modifying a by-value capture without 'mutable' is ill-formed ([expr.prim.lambda]/5).
int main() {
    int x = 1;
    auto f = [x]() { return ++x; };
    return f();
}
