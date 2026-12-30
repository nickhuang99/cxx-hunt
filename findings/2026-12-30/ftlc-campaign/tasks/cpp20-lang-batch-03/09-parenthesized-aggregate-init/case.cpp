#include <cstdio>
#include <string>
// P0960R3 parenthesized initialization of aggregates
struct Point { int x; int y; };
struct Base { int b; };
struct Derived : Base { int d; };
struct WithArr { int a[3]; int n; };
struct Str { std::string s; int k; };
int main() {
    Point p(1, 2);
    Point* heap = new Point(3, 4);
    Derived d(Base{10}, 20);
    WithArr wa({1, 2, 3}, 7);
    Str st("hi", 9);
    int arr[3](4, 5, 6);
    std::printf("%d %d %d %d %d %d %d %d %s %d %d\n", p.x, p.y, heap->x, d.b, d.d,
                wa.a[2], wa.n, st.k, st.s.c_str(), arr[0], arr[2]);
    delete heap;
    return 0;
}
