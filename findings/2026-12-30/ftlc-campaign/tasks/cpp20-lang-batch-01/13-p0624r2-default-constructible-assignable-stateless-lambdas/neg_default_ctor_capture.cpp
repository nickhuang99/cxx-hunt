// a lambda with a capture has a deleted default constructor ([expr.prim.lambda.closure]) -> ill-formed
int main() { int x = 0; auto l = [x] { return x; }; decltype(l) l2; (void)l2; return 0; }
