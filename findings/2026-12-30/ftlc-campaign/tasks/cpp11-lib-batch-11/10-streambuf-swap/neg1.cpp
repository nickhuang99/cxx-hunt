// protected basic_streambuf::swap must not be callable from outside the class
#include <streambuf>
struct B : std::streambuf { char g[4]; B() { setg(g, g, g + 1); } };
void outside(B& b, std::streambuf& o) { b.swap(o); }   // must be rejected: protected
int main() { return 0; }
