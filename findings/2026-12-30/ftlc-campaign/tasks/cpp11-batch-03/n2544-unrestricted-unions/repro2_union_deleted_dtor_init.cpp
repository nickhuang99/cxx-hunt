#include <string>
union U { int i; std::string s; };
int main() { U u = { 1 }; return u.i; }
