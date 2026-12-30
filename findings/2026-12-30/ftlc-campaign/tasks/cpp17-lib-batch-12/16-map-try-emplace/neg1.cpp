// heterogeneous key (P2363R5) is C++26 only: rejected under -std=c++17
#include <map>
#include <string>
#include <string_view>
int main(){ std::map<std::string,int,std::less<>> m; auto r = m.try_emplace(std::string_view("a"), 1); return (int)r.second; }
