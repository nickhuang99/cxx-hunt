// 重抽自 ex12：全合法，补 main 成为完整程序
void f3()
{
    float x, &r = x;
    [=] {
        decltype(x) y1;
        decltype((x)) y2 = y1;
        decltype(r) r1 = y1;
        decltype((r)) r2 = y2;
        (void)y1; (void)y2; (void)r1; (void)r2;
    }();
}
int main() { f3(); }
