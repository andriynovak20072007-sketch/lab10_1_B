#include "pch.h"
#include "CppUnitTest.h"
#include "../PR10.1.B/lab10.1.B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest101B
{
	TEST_CLASS(UnitTest101B)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			int n = 3;
			Student* arr = new Student[n];
			arr[0].physics = 5;
			arr[0].math = 3;
			arr[0].third.programming = 2;
			arr[1].physics = 4;
			arr[1].math = 3;
			arr[1].third.programming = 2;
			arr[2].physics = 4;
			arr[2].math = 5;
			arr[2].third.programming = 5;
			int low = CountLowAverage(arr, 3);
			Assert::AreEqual(2, low);
		}
	};
}
