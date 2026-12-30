void f()
{
  [](auto)
  {
    [](struct {}) {}();
  }(0);
}
