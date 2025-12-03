#include "pch.h"
#include "CppUnitTest.h"
#include "../gitpr10.2A/gitpr10.2A.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace StudentTests
{
    TEST_CLASS(StudentTests)
    {
    public:

        TEST_METHOD(TestSortStudents)
        {
            Student arr[3] = {
                {"Zeta", 2, INF, 4, 5, 5},
                {"Alpha", 1, CS, 5, 5, 5},
                {"Beta", 2, CS, 3, 4, 5}
            };

            SortStudents(arr, 3);

            Assert::AreEqual(string("Alpha"), arr[0].lastName);
            Assert::AreEqual(string("Beta"), arr[1].lastName);
            Assert::AreEqual(string("Zeta"), arr[2].lastName);
        }

        TEST_METHOD(TestCreateIndexArray)
        {
            Student arr[3] = {
                {"Zeta", 2, INF, 4, 5, 5},
                {"Alpha", 1, CS, 5, 5, 5},
                {"Beta", 2, CS, 3, 4, 5}
            };
            int idx[3];
            CreateIndexArray(arr, idx, 3);

            Assert::AreEqual(1, idx[0]);
            Assert::AreEqual(2, idx[1]);
            Assert::AreEqual(0, idx[2]);
        }

        TEST_METHOD(TestBinarySearch)
        {
            Student arr[3] = {
                {"Alpha", 1, CS, 5, 5, 5},
                {"Beta", 2, CS, 3, 4, 5},
                {"Zeta", 2, INF, 4, 5, 5}
            };

            SortStudents(arr, 3);

            int index = BinarySearch(arr, 3, "Beta", CS, 2);
            Assert::AreEqual(1, index);

            int notFound = BinarySearch(arr, 3, "Gamma", CS, 1);
            Assert::AreEqual(-1, notFound);
        }
    };
}