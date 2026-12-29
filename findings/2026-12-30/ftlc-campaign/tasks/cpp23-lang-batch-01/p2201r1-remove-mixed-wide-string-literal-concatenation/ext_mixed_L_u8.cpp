// P2201R1 negative probe: L"a" u8"b" is ill-formed since C++23.
int main() {
    const wchar_t* p = L"a" u8"b";
    return p == nullptr;
}
