#include <map>
#include <unordered_map>
#include <string>
#include <string_view>
#include <cstdio>
int main(){
  std::map<std::string, int, std::less<>> m{{"a",1},{"b",2}};
  m.try_emplace(std::string_view("c"), 3);            // P2363R5
  m.insert_or_assign(std::string_view("a"), 9);       // P2363R5
  std::printf("m=%d %d %d\n", m.find(std::string_view("a"))->second, m.at("b"), m.at("c"));
  m.insert(std::pair<std::string_view, int>("d", 4)); // P2363R5 hetero insert
  std::printf("sz=%d found=%d\n", (int)m.size(), m.contains(std::string_view("d")));
  std::unordered_map<std::string, int, std::hash<std::string>, std::equal_to<>> um{{"x",1}};
  std::map<std::string,int,std::less<>> m2;
  m2.insert_or_assign(std::string_view("k"), 5);
  std::printf("m2=%d\n", m2.begin()->second);
}
