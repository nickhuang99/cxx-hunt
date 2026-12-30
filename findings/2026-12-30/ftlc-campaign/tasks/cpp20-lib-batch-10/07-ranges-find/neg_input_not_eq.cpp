#include <algorithm>
#include <list>
struct NC{int v; bool operator==(const NC&) const = delete;};
int main(){std::list<NC> l{{1}};
  auto it=std::ranges::find(l, NC{1}); return (int)(it==l.end());}
