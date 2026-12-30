// mixing inline and nested namespace definitions is still allowed only via inline keyword form;
// this checks the two spellings name the same entity and a 'using namespace A::D' works.
namespace X::inline Y { int f() { return 2; } }
using namespace X::Y;
int main() { return f() - 2; }
