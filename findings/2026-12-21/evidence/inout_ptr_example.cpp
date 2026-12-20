// cppreference / w/cpp/utility/inout_ptr_t — Example (draft)
// Requirement: C++23 <memory>
// Design purpose: adapt a smart pointer so that a C function taking T** can both read the
// current value and write a new one; the smart pointer is reset with the result afterwards.
#include <cstdio>
#include <memory>
#include <string>

struct Person
{
    std::string name;
    int age;
};

// A foreign-style C API that can replace an object through an in/out pointer.
int C_api(Person** p, const char* name, int age)
{
    if (*p != nullptr)
        std::printf("old age: %d\n", (*p)->age);
    *p = new Person{name, age};
    return 0;
}

int main()
{
    std::unique_ptr<Person> p = std::make_unique<Person>(Person{"alice", 20});
    int rc = C_api(std::inout_ptr(p), "bob", 30);
    std::printf("rc=%d name=%s age=%d\n", rc, p->name.c_str(), p->age);
}
