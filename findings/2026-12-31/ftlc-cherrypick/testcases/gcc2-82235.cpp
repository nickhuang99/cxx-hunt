struct Foo
{
    Foo() = default;

    explicit Foo(const Foo&);
};

int main()
{
    Foo f;

    auto l = [c(f)] () {};
    l();
}
