// neg1: from_chars has no overload taking std::string (pointer range only)
#include <charconv>
#include <string>
int main(){ std::string s="1"; int v=0; auto r=std::from_chars(s, v); return (int)r.ec; }
