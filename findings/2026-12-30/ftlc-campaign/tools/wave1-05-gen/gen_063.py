from common import emit
B = "lib-063"
C = []
C.append(r'''#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  auto it = s.emplace(2);
  std::cout << s.size() << " " << *it << "\n";
  return (s.size() == 4 && *it == 2) ? 0 : 1;
}
''')
C.append(r'''#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  auto it = s.emplace_hint(s.begin(), 1);
  std::cout << s.size() << " " << *it << "\n";
  return (s.size() == 4 && *it == 1) ? 0 : 1;
}
''')
C.append(r'''#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{3, 1, 2};
  int first = *s.begin();
  std::cout << first << " " << (s.begin() != s.end()) << "\n";
  return first == 1 ? 0 : 1;
}
''')
C.append(r'''#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{3, 1, 2};
  auto it = s.end(); --it;
  std::cout << *it << " " << (s.end() == s.begin() + 3 ? 1 : 0) << "\n";
  return *it == 3 ? 0 : 1;
}
''')
C.append(r'''#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  auto r = s.rbegin();
  std::cout << *r << " " << (r != s.rend()) << "\n";
  return *r == 3 ? 0 : 1;
}
''')
C.append(r'''#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  auto r = s.rend(); --r;
  std::cout << *r << "\n";
  return *r == 1 ? 0 : 1;
}
''')
C.append(r'''#include <set>
#include <iostream>
int main() {
  std::multiset<int> s;
  auto a = s.emplace(1);
  auto b = s.emplace(1);
  auto c = s.emplace(0);
  bool ok = a != b && *a == 1 && *b == 1 && *c == 0 && s.size() == 3;
  std::cout << s.size() << " " << (a != b) << " " << *c << "\n";
  return ok ? 0 : 1;
}
''')
C.append(r'''#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  auto it = s.emplace_hint(s.end(), 4);
  std::cout << *it << " " << s.size() << "\n";
  return (*it == 4 && s.size() == 4) ? 0 : 1;
}
''')
C.append(r'''#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  int v = *s.begin();
  std::cout << v << "\n";
  return v == 1 ? 0 : 1;
}
''')
C.append(r'''#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  auto it = s.end();
  std::cout << (*--it) << "\n";
  return *it == 3 ? 0 : 1;
}
''')
C.append(r'''#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  const std::multiset<int>& cs = s;
  auto r = cs.rbegin();
  std::cout << *r << "\n";
  return *r == 3 ? 0 : 1;
}
''')
C.append(r'''#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  const std::multiset<int>& cs = s;
  auto r = cs.rend(); --r;
  std::cout << *r << "\n";
  return *r == 1 ? 0 : 1;
}
''')
C.append(r'''#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3};
  auto it = v.begin();
  *it = 10;
  std::cout << v[0] << " " << (v.begin() + 3 == v.end()) << "\n";
  return (v[0] == 10 && v.begin() + 3 == v.end()) ? 0 : 1;
}
''')
C.append(r'''#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3};
  auto it = v.end();
  std::cout << (it == v.begin() + v.size()) << " " << *(it - 1) << "\n";
  return (it == v.begin() + v.size() && *(it - 1) == 3) ? 0 : 1;
}
''')
C.append(r'''#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3};
  std::vector<int>::reverse_iterator r = v.rbegin();
  std::cout << *r << " " << *(r + 2) << "\n";
  return (*r == 3 && *(r + 2) == 1) ? 0 : 1;
}
''')
C.append(r'''#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3};
  std::vector<int>::reverse_iterator r = v.rend();
  --r;
  std::cout << *r << " " << (r != v.rend()) << "\n";
  return *r == 1 ? 0 : 1;
}
''')
C.append(r'''#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2};
  auto it = v.emplace(v.begin() + 1, 5);
  std::cout << *it << " " << v.size() << " " << v[1] << "\n";
  return (*it == 5 && v.size() == 3 && v[1] == 5) ? 0 : 1;
}
''')
C.append(r'''#include <vector>
#include <string>
#include <iostream>
int main() {
  std::vector<std::string> v;
  std::string s(1000, 'x');
  v.emplace_back(s);
  v.emplace_back(std::move(s));
  std::cout << v.size() << " " << v[0].size() << " " << v[1].size() << "\n";
  return (v.size() == 2 && v[1].size() == 1000) ? 0 : 1;
}
''')
C.append(r'''#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3};
  int first = *v.begin();
  v.insert(v.begin(), 0);
  std::cout << first << " " << v[0] << " " << *v.begin() << "\n";
  return (v[0] == 0 && *v.begin() == 0) ? 0 : 1;
}
''')
C.append(r'''#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3};
  auto it = v.end();
  bool at_end = (it == v.begin() + 3);
  int last = *(it - 1);
  std::cout << at_end << " " << last << "\n";
  return (at_end && last == 3) ? 0 : 1;
}
''')
emit(B, C)
