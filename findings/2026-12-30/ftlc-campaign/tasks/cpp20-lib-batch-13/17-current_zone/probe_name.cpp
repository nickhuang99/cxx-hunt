// probe: current_zone() 的名字随实现本地 zone 变化（gcc/clang 读 /etc/localtime=Asia/Shanghai; ftlc 仅 UTC）
#include <chrono>
#include <cstdio>
#include <string>
using namespace std::chrono;
int main(){ printf("name=%s\n", std::string(current_zone()->name()).c_str()); return 0; }
