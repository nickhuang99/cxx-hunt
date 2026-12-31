#include <vector>
#include <deque>
#include <list>
#include <set>
#include <map>
#include <type_traits>
int main(){
  std::vector<int> v{1,2,3};
  std::deque<int> d{4,5};
  std::list<int> l{6};
  std::set<int> s{7,8};
  std::map<int,int> m{{1,2}};
  bool ok = v.size()==3 && d.size()==2 && l.size()==1 && s.size()==2 && m.size()==1
         && std::is_same<std::vector<int>::value_type, int>::value
         && !v.empty() && l.front()==6;
  return ok ? 0 : 1;
}
