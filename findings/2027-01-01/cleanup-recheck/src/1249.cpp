#include <string>
union U { int i; std::string s; };
int main(){ U u; return u.i; }
