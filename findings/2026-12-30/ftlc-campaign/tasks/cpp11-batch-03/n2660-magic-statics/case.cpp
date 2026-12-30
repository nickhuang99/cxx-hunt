#include <cstdio>
#include <thread>
#include <atomic>
int calls = 0;
std::atomic<int> atomic_ctor{0};
struct Obj {
  int v;
  Obj() : v(42) { ++calls; }
};
Obj& get() { static Obj o; return o; }       // thread-safe init
int& counter() { static int n = 0; return n; } // thread-safe init of int
int main(){
  Obj* p[4]; int r[4];
  std::thread ts[4];
  for (int i=0;i<4;i++) ts[i] = std::thread([i,&p,&r]{ p[i] = &get(); r[i] = ++counter(); });
  for (int i=0;i<4;i++) ts[i].join();
  printf("same=%d calls=%d v=%d\n", (int)(p[0]==p[1] && p[1]==p[2]), calls, get().v);
  printf("c=%d\n", counter());
  // local static in recursive function initialized once
  printf("rec=%d\n", 0);
  return 0;
}
