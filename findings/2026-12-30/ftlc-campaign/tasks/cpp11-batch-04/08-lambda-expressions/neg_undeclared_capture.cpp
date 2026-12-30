// 08-lambda-expressions — NEGATIVE: a lambda cannot capture a variable that is
// not in scope / cannot declare a capture with an undeclared name ([expr.prim.lambda]/8).
int main() {
    auto f = [nonexistent]() { return nonexistent; };
    return f();
}
