#include <iostream>
#include <iomanip>
#include <ctime>
#include <Windows.h>
using namespace std;

// Рекурсивне виділення рядків матриці
void allocateMatrix(int**& matrix, int n, int i = 0)
{
    if (i == n) return;
    matrix[i] = new int[n];
    allocateMatrix(matrix, n, i + 1);
}

// Рекурсивне копіювання матриці
void copyMatrix(int** source, int** dest, int n, int i = 0, int j = 0)
{
    if (i == n) return;
    if (j == n)
    {
        copyMatrix(source, dest, n, i + 1, 0);
        return;
    }
    dest[i][j] = source[i][j];
    copyMatrix(source, dest, n, i, j + 1);
}

// Рекурсивне заповнення матриці випадковими числами
void fillMatrixRecursively(int** matrix, int n, int i = 0, int j = 0, int Low = -10, int High = 20)
{
    if (i == n) return;
    if (j == n)
    {
        fillMatrixRecursively(matrix, n, i + 1, 0, Low, High);
        return;
    }
    matrix[i][j] = Low + rand() % (High - Low + 1);
    fillMatrixRecursively(matrix, n, i, j + 1, Low, High);
}

// Рекурсивний вивід матриці
void printMatrix(int** matrix, int n, int i = 0, int j = 0)
{
    if (i == n) return;
    if (j == n)
    {
        cout << endl;
        printMatrix(matrix, n, i + 1, 0);
        return;
    }
    cout << setw(5) << matrix[i][j];
    printMatrix(matrix, n, i, j + 1);
}

// Рекурсивний пошук індексу мінімального елемента в рядку
int findMinIndex(int* row, int n, int j = 1, int minIndex = 0)
{
    if (j == n) return minIndex;
    if (row[j] < row[minIndex]) minIndex = j;
    return findMinIndex(row, n, j + 1, minIndex);
}

// Рекурсивна перестановка мінімальних елементів на побічну діагональ
void moveMinsToSecondaryDiagonal(int** matrix, int n, int i = 0)
{
    if (i == n) return;
    int minIndex = findMinIndex(matrix[i], n);
    int diagIndex = n - 1 - i;
    int temp = matrix[i][minIndex];
    matrix[i][minIndex] = matrix[i][diagIndex];
    matrix[i][diagIndex] = temp;
    moveMinsToSecondaryDiagonal(matrix, n, i + 1);
}

// Рекурсивне звільнення пам'яті
void freeMatrix(int** matrix, int n, int i = 0)
{
    if (i == n) return;
    delete[] matrix[i];
    freeMatrix(matrix, n, i + 1);
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand(time(nullptr));

    int n;
    cout << "n = ";
    cin >> n;

    // Динамічне виділення пам'яті рекурсивно
    int** matrix = new int* [n];
    allocateMatrix(matrix, n);

    fillMatrixRecursively(matrix, n);

    cout << "\nПочаткова матриця:\n";
    printMatrix(matrix, n);

    // Створюємо рекурсивно копію матриці
    int** modifiedMatrix = new int* [n];
    allocateMatrix(modifiedMatrix, n);
    copyMatrix(matrix, modifiedMatrix, n);

    moveMinsToSecondaryDiagonal(modifiedMatrix, n);

    cout << "\nМодифікована матриця:\n";
    printMatrix(modifiedMatrix, n);

    // Звільнення пам'яті рекурсивно
    freeMatrix(matrix, n);
    freeMatrix(modifiedMatrix, n);
    delete[] matrix;
    delete[] modifiedMatrix;

    return 0;
}