// minimal: unqualified ::float_denorm_style is a C++23 removal (P2614R2 deprecates, and the name is std::float_denorm_style in <limits>;
// gcc/clang: 'float_denorm_style' was not declared in this scope; ftlc accepts it and its enumerator at global scope)
int main(){ return (int)float_denorm_style::denorm_present; }
