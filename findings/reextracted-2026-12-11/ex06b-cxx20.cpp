// 重抽自 ex06：保留全部行，含 [=,*this](C++17) 与 [=,this](C++20)，需 -std=c++20
struct S2 { void f(int i); };
void S2::f(int i)
{
    [=] {};
    [=, &i] {};
    [=, *this] {};
    [=, this] {};
}
int main() { S2 s; s.f(0); }
