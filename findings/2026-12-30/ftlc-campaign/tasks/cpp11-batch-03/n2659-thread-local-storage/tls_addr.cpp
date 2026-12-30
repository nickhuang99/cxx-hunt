#include <cstdio>
#include <thread>
thread_local int x = 0;
int main(){
  int* mainp = &x; int childp_dummy = 0; bool diff = false;
  std::thread t([&]{ diff = (&x != mainp); x = 100; });
  t.join();
  printf("diff=%d main_x=%d\n", (int)diff, x);
  return 0;
}
