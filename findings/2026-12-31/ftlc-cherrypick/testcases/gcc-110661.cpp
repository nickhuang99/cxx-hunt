constexpr int test_delete_pvoid()
{
    delete static_cast<void*>(new int);
    return 0;
}

constexpr int n = test_delete_pvoid();
