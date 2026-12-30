#include <stacktrace>
#include <cstdio>
#include <string>
int main(){
    auto st = std::stacktrace::current();
    std::printf("size>=1=%d nonzero=%d begin_eq_end=%d\n",
        (int)(st.size() >= 1), (int)(st.size() != 0), (int)(st.begin() == st.end()));
    std::string s = std::to_string(st);
    std::printf("fmt_len>0=%d\n", (int)(s.size() > 0));
}
