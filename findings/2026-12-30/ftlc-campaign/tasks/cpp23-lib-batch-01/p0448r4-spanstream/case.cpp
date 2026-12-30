// P0448R4 <spanstream>
#include <spanstream>
#include <cstdio>
#include <cstring>
int main() {
    char buf[32] = "42 7 hello";
    std::ispanstream is{std::span<char>(buf, 32)};
    int a, b;
    is >> a >> b;
    char word[16] = {};
    is >> word;
    std::printf("%d %s\n", a + b, word);
    char out[32] = {};
    std::ospanstream os{std::span<char>(out, 32)};
    os << "val=" << 99;
    std::printf("%s %d\n", out, (int)os.good());
    std::spanstream ss{std::span<char>(out, 32)};
    int v = 0;
    ss >> v;  // "val=99" -> no int? skip; just check it exists
    (void)v;
    std::printf("done\n");
}
