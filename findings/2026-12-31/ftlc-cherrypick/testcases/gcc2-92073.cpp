template<int &data>
struct A {};

static thread_local int b;

A<b> a;
