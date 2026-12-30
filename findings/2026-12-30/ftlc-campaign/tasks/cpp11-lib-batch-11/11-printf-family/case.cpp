// C-style printf family from <cstdio> (C++11): printf/fprintf/sprintf/snprintf
#include <cstdio>
#include <cstring>
#include <string>
int main() {
    int r1 = std::printf("printf:%d-%s-%.2f\n", 42, "hi", 3.14159);
    std::printf("printf_ret=%d\n", r1);
    char buf[64];
    int r2 = std::snprintf(buf, sizeof buf, "%d|%s|%#x|%+d|%c", -7, "abc", 255, 9, 'Z');
    std::printf("snprintf=[%s] ret=%d strlen=%d\n", buf, r2, (int)std::strlen(buf));
    char small[4];
    int r3 = std::snprintf(small, sizeof small, "%s", "abcdefgh");
    std::printf("trunc=[%s] ret=%d\n", small, r3);
    int r4 = std::sprintf(buf, "%08.3f", 2.5);
    std::printf("sprintf=[%s] ret=%d\n", buf, r4);
    std::FILE* fp = std::tmpfile();
    if (fp) {
        int r5 = std::fprintf(fp, "file:%d", 123);
        std::rewind(fp);
        char fb[32] = {0};
        size_t n = std::fread(fb, 1, sizeof fb - 1, fp);
        std::fclose(fp);
        std::printf("fprintf_ret=%d read_n=%d data=[%s]\n", r5, (int)n, fb);
    }
    return 0;
}
