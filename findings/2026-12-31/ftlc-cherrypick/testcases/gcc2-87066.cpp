new A{}; //accepted
new B{}; //error: use of deleted function ~B()
         //this is not a odr-use of ~B because this is not
         //an array creation
new B;   //accepted
new B[1]{}; //wrongly accepted: array creation odr-use the deleted destructor
new B[1]; //wrongly accepted: array creation odr-use the deleted 