Base* ptr = new Derived{};
delete ptr; //UB
return 0;