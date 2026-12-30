#include <rcu>
#include <cstdio>
int main(){ std::rcu_domain d; (void)d; printf("ok\n"); }
