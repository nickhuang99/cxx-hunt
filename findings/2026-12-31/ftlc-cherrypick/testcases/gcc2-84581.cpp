// GCC requires this incorrect syntax...
virtual const char (&GetBuffer() const override)[MEOW];
// ...but the below is the correct syntax, which GCC rejects.
virtual const char (&GetBuffer() const)[MEOW] override;