#include "pch.h"
#include "CppUnitTest.h"
#include "E:\Документи\навчання\PR11.x\PR11.3\PR113B\113B\113B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest113B
{
	TEST_CLASS(UnitTest113B)
	{
	public:

		TEST_METHOD(TestGetThirdMark)
		{
			Student s1 = { "Ivanenko", II, KN, 4, 5 };
			s1.prog_otsin = 3;

			Student s2 = { "Petrenko", III, In, 5, 4 };
			s2.chm_otsin = 4;

			Student s3 = { "Bondar", I, ME, 3, 5 };
			s3.ped_otsin = 5;

			Assert::AreEqual(3, GetThirdMark(s1));
			Assert::AreEqual(4, GetThirdMark(s2));
			Assert::AreEqual(5, GetThirdMark(s3));
		}
	};
}