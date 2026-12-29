// P0002R1 negative probe: ++ on a bool must be rejected in C++17.
int main() {
    bool flag = false;
    ++flag;
    flag++;
    return flag ? 1 : 0;
}
