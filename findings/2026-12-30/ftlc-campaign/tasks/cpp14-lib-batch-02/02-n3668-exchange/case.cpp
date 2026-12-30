#include <utility>
#include <memory>
#include <vector>
#include <cstdio>

struct Rec { int id; const char* name; };

int main() {
    // cppreference example: exchange int and vector
    int a = 5;
    int old_a = std::exchange(a, 10);

    std::vector<int> v{1, 2, 3};
    std::vector<int> w = std::exchange(v, {4, 5});

    // move-only type: exchange transfers the old unique_ptr out
    std::unique_ptr<int> p(new int(7));
    std::unique_ptr<int> prev = std::exchange(p, std::unique_ptr<int>(new int(9)));

    // exchange with a moved-from new value leaves the source null
    std::unique_ptr<int> q(new int(11));
    std::unique_ptr<int> oldq = std::exchange(q, std::move(p));

    // self-assignment through reference (value unchanged)
    int b = 3;
    int& rb = b;
    int old_b = std::exchange(b, rb);

    bool flag = true;
    bool was = std::exchange(flag, false);

    // struct value
    Rec r{1, "one"};
    Rec nr{2, "two"};
    Rec old_r = std::exchange(r, nr);

    std::printf("old_a=%d a=%d w=%zu:%d,%d v=%zu prev=%d p=%d oldq=%d q=%s old_b=%d b=%d was=%d flag=%d r=%d:%s\n",
                old_a, a, w.size(), w[0], w[1], v.size(), *prev, p ? *p : -1, *oldq,
                q ? "nonnull" : "null", old_b, b, int(was), int(flag), old_r.id, old_r.name);
    return 0;
}
