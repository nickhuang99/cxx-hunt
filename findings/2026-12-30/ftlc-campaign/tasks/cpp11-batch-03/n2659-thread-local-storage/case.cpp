#include <cstdio>
#include <thread>
thread_local int tls = 5;
thread_local int tls_arr[3] = {1,2,3};
struct S { static thread_local int member; };
thread_local int S::member = 100;
int counter() { static thread_local int c = 0; return ++c; }
int main(){
  tls = 7; tls_arr[1] = 20;
  int observed = 0, observed2 = 0;
  std::thread t([&]{
    observed = tls;                // initial value 5 in new thread
    observed2 = S::member;         // 100
    tls = 9; S::member = 200; tls_arr[1] = 30;
    counter(); counter();
  });
  t.join();
  printf("child_saw=%d,%d parent_tls=%d member=%d arr=%d\n", observed, observed2, tls, S::member, tls_arr[1]);
  int c1 = counter(); int c2 = counter(); printf("counter=%d %d\n", c1, c2);
  return 0;
}
