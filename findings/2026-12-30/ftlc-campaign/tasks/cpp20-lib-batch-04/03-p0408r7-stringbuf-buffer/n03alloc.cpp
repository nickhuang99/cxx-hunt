#include <sstream>
#include <string>
int main(){ std::stringbuf a; a.str("abc"); std::stringbuf b(std::move(a), a.get_allocator()); return (int)(std::move(b).str()=="abc"); }
