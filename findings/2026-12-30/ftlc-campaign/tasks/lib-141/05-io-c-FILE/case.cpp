#include <cstdio>
int main() {
    std::FILE* f = std::tmpfile();
    std::fputs("abc", f);
    std::rewind(f);
    char buf[8] = {0};
    std::fread(buf, 1, 3, f);
    std::fclose(f);
    std::printf("buf=%s\n", buf);
    return 0;
}
