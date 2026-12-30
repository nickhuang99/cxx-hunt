#include <coroutine>
#include <cstdio>
struct Gen {
  struct promise_type {
    int val = 0;
    Gen get_return_object(){ return Gen{std::coroutine_handle<promise_type>::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    std::suspend_always yield_value(int v){ val = v; return {}; }
    void return_void(){}
    void unhandled_exception(){}
  };
  std::coroutine_handle<promise_type> h;
  ~Gen(){ if(h) h.destroy(); }
};
Gen counter(int n){ for(int i=0;i<n;i++) co_yield i*10; }
int main(){
  auto g = counter(3);
  int sum=0, cnt=0;
  while(!g.h.done()){ g.h.resume(); if(!g.h.done()){ sum += g.h.promise().val; ++cnt; } }
  std::coroutine_handle<> nh = std::noop_coroutine();
  std::coroutine_handle<> empty;
  std::suspend_always sa; std::suspend_never sn;
  printf("cnt=%d sum=%d done=%d noop=%d empty=%d\n", cnt, sum, (int)g.h.done(), (int)(nh.address()!=nullptr), (int)(empty.address()==nullptr));
  printf("sa=%d sn=%d\n", (int)sa.await_ready(), (int)sn.await_ready());
  auto pt = std::coroutine_traits<Gen,int>::promise_type{};
  printf("tmpl=%d\n", (int)pt.initial_suspend().await_ready());
}
