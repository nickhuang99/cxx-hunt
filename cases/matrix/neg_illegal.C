// 负向对照：确定非法（调用不存在的成员），三者都必须拒绝。
// 目的：证明 runner 的 rc!=0 不是"全部当缺陷"，正常拒绝类必须能被读到。
struct A { int x; };
int main() { A a; return a.no_such_member; }
