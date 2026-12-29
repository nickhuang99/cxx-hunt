#include <utility>
constexpr auto [x, y] = std::pair<int,int>{1,2};
int main(){ return x==1?0:1; }
