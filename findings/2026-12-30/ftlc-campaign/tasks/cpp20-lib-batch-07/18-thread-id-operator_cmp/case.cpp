// 18 operator==,!=,<,<=,>,>= (std::thread::id) (C++20 adds <=>)
// cppreference: .../en/cpp/thread/thread/id/operator_cmp.html
// Why: total ordering of thread ids so they can be keys in ordered containers; C++20 adds <=>.
#include <thread>
#include <cstdio>
#include <set>
#include <string>

int main() {
    std::thread::id a, b;
    std::thread t([&]{ a = std::this_thread::get_id(); b = std::this_thread::get_id(); });
    t.join();
    std::thread::id main_id = std::this_thread::get_id();
    printf("self=%d eq=%d\n", (int)(a == b), (int)(a == a));
    printf("vs_main=%d ne=%d\n", (int)(a != main_id), (int)(a == main_id));

    // boundary: total order — exactly one of <,>,<=,>=,== holds for any pair
    bool lt = a < main_id, gt = a > main_id, eq = a == main_id;
    bool le = a <= main_id, ge = a >= main_id;
    printf("ord=%d\n", (int)((lt + gt + eq == 1) && le == (lt || eq) && ge == (gt || eq)));

    // boundary: C++20 three-way comparison exists and is consistent with <
    bool cmp_ok = ((a <=> main_id) < 0) == lt;
    printf("spaceship=%d\n", (int)cmp_ok);

    // typical: ordered container keyed by id works (hashable/orderable)
    std::set<std::thread::id> ids{main_id, a};
    printf("set=%d\n", (int)(ids.size() == 1 + (int)(a != main_id)));
    return 0;
}
