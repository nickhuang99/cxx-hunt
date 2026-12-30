#include <thread>
#include <unordered_set>
#include <functional>
#include <cstdio>
int main(){
  std::hash<std::thread::id> h;
  std::thread::id a = std::this_thread::get_id();
  std::thread::id b = a;
  std::hash<std::thread::id> h2;
  std::unordered_set<std::thread::id> s;
  s.insert(a); s.insert(b);
  printf("same=%d stable=%d set=%zu\n", (int)(h(a) == h(b)), (int)(h(a) == h2(b)), s.size()); }
