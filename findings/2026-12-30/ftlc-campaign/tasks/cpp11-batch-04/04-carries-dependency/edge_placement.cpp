// 04-carries-dependency — NEGATIVE: attribute placement probe
// [dcl.attr.depend]/1: the attribute-token carries_dependency shall appear
// either on a function declaration or on a parameter. Placing it between
// 'int*' and the function name is a decl-specifier-sequence position, ill-formed.
int* [[carries_dependency]] f(int* p) { return p; }
int main() { int x = 1; return *f(&x); }
