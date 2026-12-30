// a heterogeneous key via a transparent comparator is C++26 (P2363R5): rejected under C++17
#include <map>
#include <string>
#include <string_view>
int main(){ std::map<std::string,int,std::less<>> m; auto r = m.insert_or_assign(std::string_view("a"), 1); return (int)r.second; }
