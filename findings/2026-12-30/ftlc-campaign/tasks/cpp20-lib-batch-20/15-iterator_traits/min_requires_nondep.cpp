// minimal repro: no iterator_traits at all — plain non-dependent invalid type requirement outside a template
struct X {};
constexpr bool b = requires { typename X::nope; };
int main(){ return b; }
