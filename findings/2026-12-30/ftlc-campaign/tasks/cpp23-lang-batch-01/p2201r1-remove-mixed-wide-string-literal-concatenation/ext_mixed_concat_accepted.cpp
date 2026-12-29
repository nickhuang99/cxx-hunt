// P2201R1 negative probe: conflicting encoding prefixes in adjacent string
// literals are ill-formed since C++23 ([lex.string] Table 13 lists the valid
// combinations only). Case: U"a" u"b".
int main() {
    const void* p = (const void*)(U"a" u"b");
    return p == nullptr;
}
