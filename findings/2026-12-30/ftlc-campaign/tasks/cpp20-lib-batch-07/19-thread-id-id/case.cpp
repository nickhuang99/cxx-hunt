// 19 std::thread::id::id (default/copy constructors) (C++11; listed C++20 in this batch)
// cppreference: .../en/cpp/thread/thread/id/id.html
// Why: an id identifies a thread; the default constructor yields the "no thread" / not-a-thread id.
#include <thread>
#include <cstdio>
#include <sstream>
#include <string>

int main() {
    // typical: default-constructed id == thread::id() and == default id
    std::thread::id d;
    printf("def=%d eqself=%d\n", (int)(d == std::thread::id()), (int)(d == d));

    // boundary: a running thread has a non-empty id, different from default
    std::thread::id got;
    std::thread t([&]{ got = std::this_thread::get_id(); });
    t.join();
    printf("nz=%d neq=%d\n", (int)(got != std::thread::id()), (int)(got != d));

    // typical: id is printable; for the default-constructed id the text is implementation-defined but
    // all three compilers use an empty id printed as their standard form (we only check non-crash + length)
    std::ostringstream os; os << d; std::string s = os.str();
    std::ostringstream os2; os2 << got; std::string s2 = os2.str();
    printf("empty_str_len=%d nonempty_str_len=%d\n", (int)s.size(), (int)(s2.size() > 0));

    // boundary: copy keeps equality (id is trivially copyable)
    std::thread::id c = got;
    printf("copy=%d\n", (int)(c == got));
    return 0;
}
