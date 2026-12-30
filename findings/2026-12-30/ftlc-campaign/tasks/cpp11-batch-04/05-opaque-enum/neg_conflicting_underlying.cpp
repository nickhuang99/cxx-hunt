// 05-opaque-enum — NEGATIVE: redeclaration with a different underlying type
// ([dcl.enum]/6: "shall not be redeclared ... with a different underlying type").
enum class C : int;
enum class C : long;
int main() { return 0; }
