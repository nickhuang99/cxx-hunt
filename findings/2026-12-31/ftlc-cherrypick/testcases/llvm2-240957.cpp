static void test1(Array a)
{
	template for(constexpr int i : {0})
	{
		a[i] = a[i + 1];
	}