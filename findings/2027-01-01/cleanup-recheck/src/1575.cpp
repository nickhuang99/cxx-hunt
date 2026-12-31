struct X {};
constexpr bool b = requires { typename X::nope; };
int main(){ return b; }
