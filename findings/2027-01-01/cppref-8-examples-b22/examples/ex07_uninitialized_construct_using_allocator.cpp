#include <iostream>
#include <memory>

struct Point
{
    int x, y;
    Point(int a, int b) : x(a), y(b) {}
};

int main()
{
    alignas(Point) unsigned char buf[sizeof(Point)] = {};
    std::allocator<Point> alloc;

    Point* p = std::uninitialized_construct_using_allocator(
                   reinterpret_cast<Point*>(buf), alloc, 3, 4);   // construct in raw storage
    std::cout << "p = (" << p->x << ", " << p->y << ")\n";
    std::destroy_at(p);
}
