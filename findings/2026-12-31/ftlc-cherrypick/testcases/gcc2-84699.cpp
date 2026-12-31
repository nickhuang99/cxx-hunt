struct s{ 
  int i;
  s()=default;
  s(const volatile s& o):i{o.i}{}
  };