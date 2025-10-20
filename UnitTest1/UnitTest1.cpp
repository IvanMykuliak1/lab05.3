#include "pch.h"
#include "CppUnitTest.h"
#include "../PR5.3/PR5.3.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			Assert::AreEqual(f(0.5), 0.5215, 0.5);
		}
	};
}
