// minimal repro: a requires-clause on a non-templated function is ill-formed
// ISO C++20 [dcl.decl]/5 "The optional requires-clause of an init-declarator or member-declarator
// shall not be present unless the declarator declares a templated function"
void bad(int) requires (sizeof(int) == 99) {}
int main() { return 0; }
