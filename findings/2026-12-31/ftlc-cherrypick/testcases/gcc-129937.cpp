
#include <coroutine>

struct Task {
  struct promise_type {
    Task get_return_object () { return {}; }
    std::suspend_never initial_suspend () { return {}; }
    std::suspend_never final_suspend () noexcept { return {}; }
    void return_void () {}
    void unhandled_exception () {}
  };
};

struct [[clang::trivial_abi]] S {
  bool alive = true;
  S () = default;
  S (const S &o) : alive (o.alive) {}
  S (S &&o) : alive (o.alive) { o.alive = false; }
  ~S () { if (!alive) __builtin_abort (); alive = false; }
};

Task coro (S) { co_return; }

int main ()
{
  S s;
  coro (s);
}
