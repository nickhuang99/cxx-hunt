// 01-initializer-lists — positive penetrating case (N2672, -std=c++11)
// Exercises: initializer_list ctor, list-init of aggregate/array, narrowing-free
// constant lists, empty braces, vector(n, v) vs vector{...} disambiguation,
// initializer_list functions/templates, std::max(initializer_list), range-for over {}.
#include <cstdio>
#include <initializer_list>
#include <vector>
#include <string>
#include <algorithm>

struct Point { int x; int y; };

struct Bag {
    int n;
    int vals[4];
    Bag(std::initializer_list<int> xs) : n(0) {
        for (int x : xs) if (n < 4) vals[n++] = x;
    }
};

int sum(std::initializer_list<int> xs) {
    int s = 0;
    for (int x : xs) s += x;
    return s;
}

template <class T>
T pick_min(std::initializer_list<T> xs) {
    T m = *xs.begin();
    for (T x : xs) if (x < m) m = x;
    return m;
}

struct Two {
    int a;
    int b;
    Two(int p, int q) : a(p + q), b(p * q) {}
};

int main() {
    Point p{3, 4};
    int a[] = {1, 2, 3};
    int a2[]{5, 6};
    std::vector<int> v{10, 20, 30};
    std::vector<int> v3(3, 7);
    std::vector<int> empty{};
    Bag b{1, 2, 3, 4, 5};
    std::string s{"lit"};
    Two t{2, 5};          // paren ctor selected by braces (no initializer_list ctor)
    int tot = sum({4, 5, 6});
    double mn = pick_min<double>({3.5, -1.5, 2.25});
    int mx = std::max({2, 9, 4});
    int acc = 0;
    for (int x : {1, 2, 3}) acc += x;
    std::printf("p %d %d a %d %d %d a2 %d %d v %d %d %d v3 %d %d %d empty %d bag %d %d %d s %d t %d %d tot %d mn %.2f mx %d acc %d\n",
                p.x, p.y, a[0], a[1], a[2], a2[0], a2[1],
                v[0], v[1], v[2], v3[0], v3[1], v3[2], (int)empty.size(),
                b.n, b.vals[0], b.vals[3], (int)s.size(), t.a, t.b, tot, mn, mx, acc);
    return 0;
}
