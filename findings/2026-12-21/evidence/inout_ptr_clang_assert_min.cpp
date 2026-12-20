#include <memory>
#include <string>
struct Person { std::string name; int age; };
int C_api(Person** p, const char* name, int age) { *p = new Person{name, age}; return 0; }
int main() {
    std::unique_ptr<Person> p = std::make_unique<Person>(Person{"alice", 20});
    int rc = C_api(std::inout_ptr(p), "bob", 30);
    return rc;
}
