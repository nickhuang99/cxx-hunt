#include <set>
struct NoCmp { int v; };
int main() {
  // set requires key_compare to order the key with '<'; a key without '<' is rejected
  std::set<NoCmp> s;
  s.insert({1});
  bool r = (s == s);
  (void)r;
  return 0;
}
