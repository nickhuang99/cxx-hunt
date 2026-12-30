#include <streambuf>
struct D : std::streambuf { };
int main(){ D a, b; static_cast<std::streambuf&>(a) = b; return 0; }
