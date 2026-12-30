#include <stacktrace>
#include <type_traits>
#include <cstdio>
#include <string>
int main(){
    auto st = std::stacktrace::current();
    if (st.empty()) { std::printf("empty\n"); return 0; }
    const std::stacktrace_entry& e = st[0];
    std::string d = e.description();
    std::printf("nonempty=%d has_line=%d name_len=%d file_len=%d\n",
        (int)!d.empty(), (int)(e.source_line() > 0), (int)e.source_file().size(), (int)d.size());
}
