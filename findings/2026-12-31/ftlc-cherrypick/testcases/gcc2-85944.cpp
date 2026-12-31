constexpr bool operator==(const array&) const
{
  if (data() == nullptr)
    throw 1;
  return true;
}