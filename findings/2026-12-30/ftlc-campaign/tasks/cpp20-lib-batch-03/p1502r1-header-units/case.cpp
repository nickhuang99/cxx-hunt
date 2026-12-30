// P1502R1 — Standard library header units (C++20)
// A header unit is imported:  import <vector>;  — not #include.
// This is the explicit test: a module-style import of a standard header, no #include.
import <vector>;
import <string>;
import <iostream>;

int main() {
    std::vector<std::string> v{"a", "bc"};
    v.push_back(std::string("def"));
    std::cout << v.size() << " " << v[2] << "\n";
    return 0;
}
