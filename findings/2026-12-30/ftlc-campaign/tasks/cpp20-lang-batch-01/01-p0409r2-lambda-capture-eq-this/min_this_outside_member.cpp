// minimal repro: [=, this] in a non-member function — ill-formed per [expr.prim.lambda.capture]
int main() { auto l = [=, this] { return 1; }; return l(); }
