// 重抽自 ex06：只保留 C++11 基准合法行（剔除 *this/this 版本敏感行）
struct S2 { void f(int i); };
void S2::f(int i)
{
    [=] {};
    [=, &i] {};
}
int main() { S2 s; s.f(0); }
