// 反例: weekday_last 的 ctor 是 explicit —— 拷贝初始化必须失败
#include <chrono>
int main(){ std::chrono::weekday_last wl = std::chrono::weekday{5}; (void)wl; return 0; }
