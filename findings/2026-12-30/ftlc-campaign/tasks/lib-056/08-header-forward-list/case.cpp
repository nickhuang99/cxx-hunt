#include <forward_list>
#include <iostream>
int main() {
  std::forward_list<int> fl{1, 2, 3};
  fl.push_front(0);
  fl.insert_after(fl.begin(), 9);
  fl.remove(2);
  int n = 0; for (int x : fl) { (void)x; n++; }
  std::cout << n << " " << fl.front() << "\n";
  return (n == 4 && fl.front() == 0) ? 0 : 1;
}
