// 反例: 拷贝初始化 `last_spec s = {};` 必须失败（explicit default ctor, [time.cal.last]）
// gcc/clang cc=1 ; ftlc cc=0 -> DIFF (candidate bug)
#include <chrono>
int main(){ std::chrono::last_spec s = {}; (void)s; return 0; }
