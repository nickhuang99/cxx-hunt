#include <streambuf>
struct B : std::streambuf {};
void f(B& b, std::streambuf& o){ b.swap(o); }
int main(){ return 0; }
