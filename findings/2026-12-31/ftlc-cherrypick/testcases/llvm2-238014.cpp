void foo(int);
void extract(int*);

template <typename T>
void test() {
    using Type = decltype(foo(T{}));
    extract(Type{});
}

struct Bar {};

void run() { test<Bar>(); }
