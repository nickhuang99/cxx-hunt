// neg1: from_chars takes a pointer range, not std::string
#include <charconv>
#include <string>
int main(){ std::string s="1"; int v=0; auto r = std::from_chars(s, v); return (int)r.ec; }
