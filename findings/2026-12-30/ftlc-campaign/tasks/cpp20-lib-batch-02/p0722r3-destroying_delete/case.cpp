#include <new>
#include <type_traits>
#include <iostream>

struct Resource {
    static int destroyed;
    static int deleted;
    int id;
    explicit Resource(int i) : id(i) {}
    ~Resource() { ++destroyed; }
    void operator delete(Resource* p, std::destroying_delete_t) {
        ++deleted;
        std::destroy_at(p);          // the destroying delete must run the destructor itself
        ::operator delete(p);
    }
};
int Resource::destroyed = 0;
int Resource::deleted = 0;

static_assert(sizeof(std::destroying_delete_t) == sizeof(std::destroying_delete_t));
static_assert(std::is_empty_v<std::destroying_delete_t>);

int main() {
    Resource* r = new Resource(7);
    int id = r->id;
    delete r;
    std::cout << "id=" << id << " destroyed=" << Resource::destroyed
              << " deleted=" << Resource::deleted << "\n";
    return 0;
}
