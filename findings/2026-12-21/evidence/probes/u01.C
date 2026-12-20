// requires-clause on lambda without template head: grammar [expr.prim.lambda.general]
int main(){ auto f = []() requires true { return 1; }; return f(); }
