#include <charconv>
int main(){ char b[8]; auto r = std::to_chars(b, b+8, 7); bool ok = (bool)r; (void)ok; }
