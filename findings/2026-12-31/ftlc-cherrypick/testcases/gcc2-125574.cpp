struct Vec {};

// Must be Vec&, Vec compiles
bool ok(const Vec&) {
    return true;
}

Vec f()
    post(r: true)
    post(r: ok(r))
{
    return {};
}
