#include <spanstream>
#include <span>
#include <cstdio>
#include <type_traits>
#include <utility>
int main(){
    char ba[8] = {}, bb[8] = {};
    std::spanbuf x{std::span<char>(ba, 8), std::ios_base::out};
    std::spanbuf y{std::span<char>(bb, 8), std::ios_base::out};
    x.sputn("aa", 2); y.sputn("bbb", 3);
    std::spanbuf& ref = (x = std::move(y));
    std::printf("A:%d|%zu|%zu\n", (int)(&ref == &x), x.span().size(), x.span().data() == bb ? 1u : 0u);
    x.sputn("Z", 1);
    std::printf("B:%.4s\n", bb);
    std::printf("C:%lld\n", (long long)x.pubseekoff(0, std::ios_base::end, std::ios_base::out));
    static_assert(std::is_move_assignable_v<std::spanbuf>, "spanbuf must be move assignable");
    std::printf("D:ok\n");
    return 0;
}
