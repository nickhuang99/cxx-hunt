from common import emit
B = "lib-053"
C = []
C.append(r'''#include <thread>
#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> n(0);
  auto f = [&](int v){ struct S { std::atomic<int>* p; int v; ~S(){ p->fetch_add(v); } } s{&n, v}; (void)s; };
  std::thread a(f, 1), b(f, 2);
  a.join(); b.join();
  n += 0;
  std::cout << n.load() << "\n";
  return n.load() == 3 ? 0 : 1;
}
''')
C.append(r'''#include <future>
#include <iostream>
int main() {
  std::future_status s = std::future_status::ready;
  std::future_status d = std::future_status::deferred;
  std::cout << (s != d) << "\n";
  return (s == std::future_status::ready && d == std::future_status::deferred) ? 0 : 1;
}
''')
C.append(r'''#include <future>
#include <iostream>
int main() {
  std::promise<int> p;
  std::future<int> f = p.get_future();
  p.set_value(21);
  int v = f.get() * 2;
  std::cout << v << "\n";
  return v == 42 ? 0 : 1;
}
''')
C.append(r'''#include <future>
#include <iostream>
int main() {
  std::promise<int> p;
  std::future<int> f = p.get_future();
  p.set_value(5);
  bool ok = f.valid();
  int v = f.get();
  std::cout << ok << " " << v << " " << f.valid() << "\n";
  return (ok && v == 5 && !f.valid()) ? 0 : 1;
}
''')
C.append(r'''#include <future>
#include <iostream>
int main() {
  std::promise<int> p;
  std::shared_future<int> sf = p.get_future().share();
  p.set_value(9);
  int a = sf.get(), b = sf.get();
  std::cout << a << b << " " << (sf.valid() ? 1 : 0) << "\n";
  return (a == 9 && b == 9 && sf.valid()) ? 0 : 1;
}
''')
C.append(r'''#include <future>
#include <iostream>
int main() {
  std::promise<int> p;
  std::packaged_task<int(int)> task([&](int x){ return x * 2; });
  std::future<int> f = task.get_future();
  task(21);
  int v = f.get();
  std::cout << v << "\n";
  return v == 42 ? 0 : 1;
}
''')
C.append(r'''#include <future>
#include <iostream>
int main() {
  std::future<int> f = std::async(std::launch::deferred, []{ return 3; });
  std::cout << f.get() << "\n";
  std::future<int> g = std::async(std::launch::async, []{ return 4; });
  std::launch l = std::launch::async | std::launch::deferred;
  (void)l;
  return g.get() == 4 ? 0 : 1;
}
''')
C.append(r'''#include <future>
#include <chrono>
#include <iostream>
int main() {
  std::future<int> f = std::async(std::launch::async, []{ return 1; });
  std::future_status st = f.wait_for(std::chrono::seconds(5));
  int v = f.get();
  std::cout << (st == std::future_status::ready) << " " << v << "\n";
  return (st == std::future_status::ready && v == 1) ? 0 : 1;
}
''')
C.append(r'''#include <future>
#include <iostream>
int main() {
  std::future_error e(std::future_errc::broken_promise);
  std::cout << e.code().message() << "\n";
  return 0;
}
''')
C.append(r'''#include <future>
#include <iostream>
int main() {
  std::error_code ec = std::make_error_code(std::future_errc::future_already_retrieved);
  std::cout << ec.category().name() << " " << ec.value() << "\n";
  return 0;
}
''')
C.append(r'''#include <future>
#include <iostream>
int main() {
  auto c = std::future_category();
  std::cout << c.name() << "\n";
  return 0;
}
''')
C.append(r'''#include <future>
#include <cctype>
#include <string>
#include <iostream>
int main() {
  std::string s = "Future_Errc";
  struct helper { static std::string low(const std::string& x){ std::string r; for(char c:x) r += (char)std::tolower(c); return r; } };
  std::cout << helper::low(s) << "\n";
  return 0;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic_flag f = ATOMIC_FLAG_INIT;
  bool a = f.test_and_set();
  bool b = f.test_and_set();
  std::cout << a << b << "\n";
  f.clear();
  return (!a && b) ? 0 : 1;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(3);
  std::atomic<int> b{4};
  std::atomic<int> c = ATOMIC_VAR_INIT(5);
  std::cout << a.load() << b.load() << c.load() << "\n";
  return (a.load() == 3 && b.load() == 4 && c.load() == 5) ? 0 : 1;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a = ATOMIC_VAR_INIT(7);
  std::cout << a.load() << "\n";
  return a.load() == 7 ? 0 : 1;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic_flag f = ATOMIC_FLAG_INIT;
  f.test_and_set();
  f.clear();
  std::cout << (f.test_and_set() == false) << "\n";
  return 0;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(1), b(2);
  a.store(3, std::memory_order_relaxed);
  a.store(5, std::memory_order_release);
  int x = a.load(std::memory_order_acquire);
  std::memory_order mo = std::memory_order_seq_cst;
  bool ok = (mo == std::memory_order_seq_cst) && (a.compare_exchange_strong(x, 5, std::memory_order_acq_rel));
  (void)b;
  std::cout << x << " " << ok << "\n";
  return (x == 5 && ok) ? 0 : 1;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(1);
  int v = a.load();
  std::atomic<int*> p(nullptr);
  std::atomic_signal_fence(std::memory_order_acq_rel);
  std::atomic<int> b(2);
  int y = b.exchange(v);
  std::cout << y << " " << a.load() << "\n";
  return y == 2 ? 0 : 1;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic_thread_fence(std::memory_order_acquire);
  std::atomic<int> a(1);
  a.store(2, std::memory_order_relaxed);
  std::atomic_thread_fence(std::memory_order_release);
  std::cout << a.load() << "\n";
  return a.load() == 2 ? 0 : 1;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(1);
  a.store(7);
  std::cout << a.load() << "\n";
  return a.load() == 7 ? 0 : 1;
}
''')
emit(B, C)
