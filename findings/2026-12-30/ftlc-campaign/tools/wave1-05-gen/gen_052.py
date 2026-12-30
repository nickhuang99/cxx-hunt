from common import emit
B = "lib-052"
C = []
C.append(r'''#include <memory>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v(std::allocator_arg, std::allocator<int>(), 3, 5);
  std::cout << v.size() << " " << v[0] << "\n";
  return (v.size() == 3 && v[0] == 5) ? 0 : 1;
}
''')
C.append(r'''#include <utility>
#include <tuple>
#include <iostream>
struct P { int a; double b; P(int x, double y) : a(x), b(y) {} };
int main() {
  std::pair<int, P> p(std::piecewise_construct, std::forward_as_tuple(7), std::forward_as_tuple(1, 2.5));
  std::cout << p.first << " " << p.second.a << " " << p.second.b << "\n";
  return (p.first == 7 && p.second.a == 1) ? 0 : 1;
}
''')
C.append(r'''// FLAGS: -pthread
#include <filesystem>
#include <iostream>
int main() {
  std::filesystem::path p("/a/b");
  std::cout << p.filename().string() << "\n";
  return 0;
}
''')
C.append(r'''#include <thread>
#include <iostream>
int main() {
  auto id = std::this_thread::get_id();
  bool ok = id != std::thread::id();
  std::cout << ok << " " << (std::hash<std::thread::id>()(id) == std::hash<std::thread::id>()(id)) << "\n";
  return ok ? 0 : 1;
}
''')
C.append(r'''#include <thread>
#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> x(0);
  std::thread t([&]{ x.fetch_add(1); });
  t.join();
  std::this_thread::yield();
  std::cout << x.load() << "\n";
  return x.load() == 1 ? 0 : 1;
}
''')
C.append(r'''#include <thread>
#include <chrono>
#include <iostream>
int main() {
  auto t0 = std::chrono::steady_clock::now();
  std::this_thread::sleep_for(std::chrono::milliseconds(20));
  auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count();
  std::cout << (ms >= 10) << "\n";
  return ms >= 10 ? 0 : 1;
}
''')
C.append(r'''#include <thread>
#include <chrono>
#include <iostream>
int main() {
  auto p = std::chrono::system_clock::now() + std::chrono::milliseconds(5);
  std::this_thread::sleep_until(p);
  std::cout << "done\n";
  return 0;
}
''')
C.append(r'''// FLAGS: -pthread
#include <thread>
#include <mutex>
#include <iostream>
int main() {
  std::mutex m;
  int x = 0;
  { std::lock_guard<std::mutex> g(m); x = 1; }
  m.lock(); bool try0 = m.try_lock(); m.unlock();
  std::cout << x << " " << try0 << "\n";
  return (x == 1 && !try0) ? 0 : 1;
}
''')
C.append(r'''// FLAGS: -pthread
#include <thread>
#include <mutex>
#include <iostream>
int main() {
  std::recursive_mutex m;
  m.lock(); m.lock();
  bool ok = m.try_lock();
  m.unlock(); m.unlock(); m.unlock();
  std::cout << ok << "\n";
  return ok ? 0 : 1;
}
''')
C.append(r'''#include <thread>
#include <mutex>
#include <chrono>
#include <iostream>
int main() {
  std::timed_mutex m;
  bool a = m.try_lock_for(std::chrono::milliseconds(5));
  if (a) m.unlock();
  bool b = m.try_lock_until(std::chrono::steady_clock::now() + std::chrono::milliseconds(5));
  if (b) m.unlock();
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
''')
C.append(r'''#include <thread>
#include <mutex>
#include <chrono>
#include <iostream>
int main() {
  std::recursive_timed_mutex m;
  m.lock();
  bool a = m.try_lock_for(std::chrono::milliseconds(1));
  m.unlock(); m.unlock();
  std::cout << a << "\n";
  return a ? 0 : 1;
}
''')
C.append(r'''#include <thread>
#include <mutex>
#include <iostream>
int main() {
  std::mutex m1, m2;
  { std::lock(m1, m2); }
  m1.unlock(); m2.unlock();
  std::lock_guard<std::mutex> g(std::adopt_lock, m1);
  std::cout << "locked\n";
  return 0;
}
''')
C.append(r'''#include <mutex>
#include <iostream>
int main() {
  std::mutex m;
  { std::lock_guard<std::mutex> g(m, std::adopt_lock); }
  std::unique_lock<std::mutex> u(m, std::defer_lock);
  bool d = u.owns_lock();
  u.lock();
  std::cout << d << " " << u.owns_lock() << "\n";
  return (!d && u.owns_lock()) ? 0 : 1;
}
''')
C.append(r'''#include <mutex>
#include <iostream>
int main() {
  std::mutex m;
  std::unique_lock<std::mutex> u(m);
  bool ok = u.owns_lock();
  u.unlock();
  ok = ok && !u.owns_lock();
  u.lock();
  u.release();
  m.unlock();
  std::cout << ok << "\n";
  return ok ? 0 : 1;
}
''')
C.append(r'''// FLAGS: -pthread
#include <thread>
#include <mutex>
#include <atomic>
#include <iostream>
int main() {
  std::once_flag f;
  std::atomic<int> n(0);
  auto f1 = [&]{ std::call_once(f, [&]{ n.fetch_add(1); }); };
  std::thread a(f1), b(f1);
  a.join(); b.join();
  std::cout << n.load() << "\n";
  return n.load() == 1 ? 0 : 1;
}
''')
C.append(r'''#include <mutex>
#include <iostream>
int main() {
  std::once_flag f;
  int n = 0;
  std::call_once(f, [&]{ n = 42; });
  try { std::call_once(f, [&]{ n = 7; }); }
  catch (const std::system_error&) { std::cout << "se\n"; return 1; }
  std::cout << n << "\n";
  return n == 42 ? 0 : 1;
}
''')
C.append(r'''#include <mutex>
#include <iostream>
int main() {
  std::mutex m;
  std::unique_lock<std::mutex> u(m);
  bool t = u.try_lock();
  u.unlock();
  bool ok = u.try_lock();
  std::cout << t << " " << ok << "\n";
  return (!t && ok) ? 0 : 1;
}
''')
C.append(r'''#include <mutex>
#include <iostream>
int main() {
  std::lock_tag tag = std::defer_lock_t();
  static_assert(std::is_same<std::defer_lock_t, decltype(std::defer_lock)>::value, "x");
  (void)tag;
  std::lock_guard<std::mutex> g2(std::try_to_lock_t(), *new std::mutex);
  std::cout << "tags\n";
  return 0;
}
''')
C.append(r'''#include <condition_variable>
#include <mutex>
#include <thread>
#include <iostream>
int main() {
  std::mutex m; std::condition_variable cv; bool ready = false;
  std::thread t([&]{ { std::lock_guard<std::mutex> g(m); ready = true; } cv.notify_one(); });
  { std::unique_lock<std::mutex> u(m); cv.wait(u, [&]{ return ready; }); }
  t.join();
  std::cout << ready << "\n";
  return ready ? 0 : 1;
}
''')
C.append(r'''#include <condition_variable>
#include <mutex>
#include <chrono>
#include <iostream>
int main() {
  std::mutex m; std::condition_variable_any cv; bool ready = false;
  { std::unique_lock<std::mutex> u(m);
    auto st = cv.wait_for(u, std::chrono::milliseconds(1), [&]{ return ready; });
    std::cout << st << "\n";
    return st ? 1 : 0; }
}
''')
emit(B, C)
