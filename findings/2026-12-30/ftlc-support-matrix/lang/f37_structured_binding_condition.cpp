#include <utility>
int main(){ if (auto [a,b] = std::pair<int,int>{1,2}; a==1) return 0; return 1; }
