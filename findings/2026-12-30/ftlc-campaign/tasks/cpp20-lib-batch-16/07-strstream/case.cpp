#include <strstream>
int main(){ char b[16]; std::strstream s(b, sizeof b); s << 1 << std::ends; return 0; }
