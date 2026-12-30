// a plain non-template call where the name is not visible and ADL doesn't find it: ill-formed
namespace N { struct S {}; }
int main() { N::S s; return f(s); }
