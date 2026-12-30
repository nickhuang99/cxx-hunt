struct Foo {
    Foo()
        post(empty())
        = default;

    bool empty() const { return ptr == nullptr; }

    int* ptr = nullptr;
};

void f() {
    Foo f;
}
