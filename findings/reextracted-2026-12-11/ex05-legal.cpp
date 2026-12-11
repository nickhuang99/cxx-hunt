// 重抽自 cppreference lambda capture 示例：只保留标 // OK 的合法行，剔除 [&, &i] 反例
struct S2 { void f(int i); };
void S2::f(int i)
{
    [&] {};
    [&, i] {};
    [&, this] {};
    [&, this, i] {};
}
int main() { S2 s; s.f(0); }
