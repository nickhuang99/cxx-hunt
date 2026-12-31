struct countinfo {
  int totalcount, indexcount;
  };

struct thing1 {
  int count;
  char buffer[] __attribute__((counted_by(count)));
  };

struct thing2 {
  struct countinfo count;
  char buffer[] __attribute__((counted_by(count.totalcount)));
  };
