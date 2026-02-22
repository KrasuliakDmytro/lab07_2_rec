#include "pch.h"
#include "CppUnitTest.h"
#include "../lab07.2_rec/lab07.2_rec.cpp"


using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
            int row[] = { 5, 2, 9, 1, 4 };
            int minIdx = findMinIndex(row, 5);
            Assert::AreEqual(3, minIdx); // мінімальний елемент 1 на індексі 3
        }

        TEST_METHOD(TestCopyMatrix)
        {
            int n = 3;
            int** src = new int* [n];
            int** dest = new int* [n];
            for (int i = 0; i < n; i++)
            {
                src[i] = new int[n] { i + 1, i + 2, i + 3 };
                dest[i] = new int[n];
            }

            copyMatrix(src, dest, n);

            for (int i = 0; i < n; i++)
            {
                for (int j = 0; j < n; j++)
                {
                    Assert::AreEqual(src[i][j], dest[i][j]);
                }
            }

            for (int i = 0; i < n; i++)
            {
                delete[] src[i];
                delete[] dest[i];
            }
            delete[] src;
            delete[] dest;
        }

        TEST_METHOD(TestMoveMinsToSecondaryDiagonal)
        {
            int n = 3;
            int** matrix = new int* [n];
            for (int i = 0; i < n; i++)
                matrix[i] = new int[n];

            // Приклад матриці
            matrix[0][0] = 5; matrix[0][1] = 2; matrix[0][2] = 9;
            matrix[1][0] = 8; matrix[1][1] = 1; matrix[1][2] = 4;
            matrix[2][0] = 7; matrix[2][1] = 6; matrix[2][2] = 3;

            moveMinsToSecondaryDiagonal(matrix, n);

            // Перевірка побічної діагоналі
            Assert::AreEqual(2, matrix[0][2]); // мінімум першого рядка
            Assert::AreEqual(1, matrix[1][1]); // мінімум другого рядка
            Assert::AreEqual(3, matrix[2][0]); // мінімум третього рядка

            for (int i = 0; i < n; i++)
                delete[] matrix[i];
            delete[] matrix;
		}
	};
}
