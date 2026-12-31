struct foo
{
    foo operator+(foo const &rhs) const { throw; }
};