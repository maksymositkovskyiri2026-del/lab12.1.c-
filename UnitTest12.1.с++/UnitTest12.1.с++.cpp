#include "pch.h"
#include "CppUnitTest.h"
#include <vector>
#include <fstream>
#include <cstdio>
#include "../lab12.1.c++/main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest19
{
	static void writeInts(const string& name, const vector<int>& v)
	{
		ofstream fout(name, ios::binary);
		for (int x : v)
			fout.write((char*)&x, sizeof(x));
	}

	static vector<int> readInts(const string& name)
	{
		vector<int> v;
		ifstream fin(name, ios::binary);
		int x;
		while (fin.read((char*)&x, sizeof(x)))
			v.push_back(x);
		return v;
	}

	TEST_CLASS(UnitTest19)
	{
	public:
		TEST_METHOD(MixedNumbers)
		{
			writeInts("test_in.bin", { 2, 3, 4, 5, 8, 7, 10, 1 });

			bool ok = writeOddPrefixSums("test_in.bin", "test_out.bin");

			Assert::IsTrue(ok);
			vector<int> expected = { 3, 8, 15, 16 };
			Assert::IsTrue(expected == readInts("test_out.bin"));

			remove("test_in.bin");
			remove("test_out.bin");
		}

		TEST_METHOD(OnlyEvenNumbers)
		{
			writeInts("test_in.bin", { 2, 4, 6, 8 });

			bool ok = writeOddPrefixSums("test_in.bin", "test_out.bin");

			Assert::IsTrue(ok);
			Assert::AreEqual((size_t)0, readInts("test_out.bin").size());

			remove("test_in.bin");
			remove("test_out.bin");
		}

		TEST_METHOD(OnlyOddNumbers)
		{
			writeInts("test_in.bin", { 1, 3, 5, 7 });

			bool ok = writeOddPrefixSums("test_in.bin", "test_out.bin");

			Assert::IsTrue(ok);
			vector<int> expected = { 1, 4, 9, 16 };
			Assert::IsTrue(expected == readInts("test_out.bin"));

			remove("test_in.bin");
			remove("test_out.bin");
		}

		TEST_METHOD(NegativeOddNumbers)
		{
			writeInts("test_in.bin", { -3, 4, 5, -7 });

			bool ok = writeOddPrefixSums("test_in.bin", "test_out.bin");

			Assert::IsTrue(ok);
			vector<int> expected = { -3, 2, -5 };
			Assert::IsTrue(expected == readInts("test_out.bin"));

			remove("test_in.bin");
			remove("test_out.bin");
		}

		TEST_METHOD(EmptyInputFile)
		{
			writeInts("test_in.bin", {});

			bool ok = writeOddPrefixSums("test_in.bin", "test_out.bin");

			Assert::IsTrue(ok);
			Assert::AreEqual((size_t)0, readInts("test_out.bin").size());

			remove("test_in.bin");
			remove("test_out.bin");
		}

		TEST_METHOD(MissingInputFile)
		{
			remove("no_such_file.bin");

			bool ok = writeOddPrefixSums("no_such_file.bin", "test_out.bin");

			Assert::IsFalse(ok);
			remove("test_out.bin");
		}
	};
}