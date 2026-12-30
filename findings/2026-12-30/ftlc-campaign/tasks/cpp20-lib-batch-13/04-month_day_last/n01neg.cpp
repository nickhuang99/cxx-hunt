// 反例: month_day_last(const month&) 是 explicit —— 拷贝初始化必须失败
#include <chrono>
int main(){ std::chrono::month_day_last m = std::chrono::month{2}; (void)m; return 0; }
