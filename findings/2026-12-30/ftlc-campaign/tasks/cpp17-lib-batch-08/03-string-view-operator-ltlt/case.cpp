#include <string_view>
#include <iostream>
#include <sstream>
#include <iomanip>
int main() {
    std::string_view sv = "abc";
    std::ostringstream plain;
    plain << sv;
    std::cout << "p=" << plain.str() << "\n";
    std::ostringstream pad;
    pad << std::setw(6) << std::setfill('.') << sv << "|";
    std::cout << "pad=" << pad.str() << " w=" << pad.width() << "\n";
    std::ostringstream left;
    left << std::left << std::setw(5) << sv << "|";
    std::cout << "l=" << left.str() << "\n";
    std::string_view emb("a\0b", 3);
    std::ostringstream eo;
    eo << emb;
    std::cout << "emb=" << eo.str().size() << "\n";
    std::wostringstream wo;
    wo << std::wstring_view(L"wide");
    std::wcout << L"w=" << wo.str() << L" " << wo.str().size() << L"\n";
    std::ostringstream em;
    em << std::string_view();
    std::cout << "empty=" << em.str().size() << "\n";
    return 0;
}
