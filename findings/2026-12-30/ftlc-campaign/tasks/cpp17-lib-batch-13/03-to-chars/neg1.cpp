// neg1: to_chars overload for bool is deleted (cppreference to_chars (2))
#include <charconv>
int main(){ char b[8]; auto r = std::to_chars(b, b+8, true); return (int)r.ec; }
