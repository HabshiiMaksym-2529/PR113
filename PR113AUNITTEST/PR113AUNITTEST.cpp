#include "pch.h"
#include "CppUnitTest.h"
#include "E:\Документи\навчання\PR11.x\PR11.3\PR113A\PR113A\PR113A.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace PR113AUNITTEST
{
	TEST_CLASS(PR113AUNITTEST)
	{
	public:
		
		TEST_METHOD(TestComesBeforeStudent)
		{
			Student a = { "Ivanenko", II, ME, 3, 3, 3 }; // avg = 3.00
			Student b = { "Petrenko", II, ME, 4, 4, 4 }; // avg = 4.00
			Student c = { "Bondar",   II, KN, 4, 4, 4 }; // avg = 4.00
			Student d = { "Andriiv",  II, KN, 4, 4, 4 }; // avg = 4.00

			Assert::IsTrue(ComesBefore(a, b));
			Assert::IsTrue(ComesBefore(b, c));
			Assert::IsTrue(ComesBefore(d, c));
			Assert::IsFalse(ComesBefore(c, d));
		}
	};
}
