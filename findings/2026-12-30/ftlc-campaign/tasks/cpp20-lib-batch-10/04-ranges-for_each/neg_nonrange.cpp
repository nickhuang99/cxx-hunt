#include <algorithm>
int main(){int x=0; std::ranges::for_each(42, [](int v){x+=v;}); return x;}
