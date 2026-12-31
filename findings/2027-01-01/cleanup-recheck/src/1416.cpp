#include <map>
int main(){ std::map<int, const int> m{{1,1}}; m.insert_or_assign(1, 5); return (int)m.size(); }
