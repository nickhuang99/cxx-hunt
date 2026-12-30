#include <string>
union U { int i; std::string s; U() : i(3) {} };
int main(){ U u; return u.i; }
