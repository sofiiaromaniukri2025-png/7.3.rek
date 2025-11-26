#include <iostream>
#include <iomanip>
#include <time.h>
using namespace std;

// Функції введення та виведення матриці рекурсивно
void InputRow(int** a, int rowNo, int colCount, int colNo)
{
    cout << "a[" << rowNo << "][" << colNo << "] = ";
    cin >> a[rowNo][colNo];
    if (colNo < colCount - 1)
        InputRow(a, rowNo, colCount, colNo + 1);
}

void InputRows(int** a, int rowCount, int colCount, int rowNo)
{
    InputRow(a, rowNo, colCount, 0);
    if (rowNo < rowCount - 1)
        InputRows(a, rowCount, colCount, rowNo + 1);
}

void PrintRow(int** a, int rowNo, int colCount, int colNo)
{
    cout << setw(4) << a[rowNo][colNo];
    if (colNo < colCount - 1)
        PrintRow(a, rowNo, colCount, colNo + 1);
    else
        cout << endl;
}

void PrintRows(int** a, int rowCount, int colCount, int rowNo)
{
    PrintRow(a, rowNo, colCount, 0);
    if (rowNo < rowCount - 1)
        PrintRows(a, rowCount, colCount, rowNo + 1);
    else
        cout << endl;
}

// Функція, яка повертає кількість рядків без нульових елементів
bool RowHasZero(int** a, int rowNo, int colCount, int colNo)
{
    if (colNo >= colCount) return false;
    if (a[rowNo][colNo] == 0) return true;
    return RowHasZero(a, rowNo, colCount, colNo + 1);
}

int CountRowsNoZero(int** a, int rowCount, int colCount, int rowNo)
{
    if (rowNo >= rowCount) return 0;
    int countRest = CountRowsNoZero(a, rowCount, colCount, rowNo + 1);
    if (!RowHasZero(a, rowNo, colCount, 0))
        return 1 + countRest;
    else
        return countRest;
}

// Функція знаходження максимального числа, яке зустрічається більше одного разу
void MaxDuplicate(int** a, int rowCount, int colCount, int& maxDup)
{
    maxDup = INT_MIN;
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
        {
            int val = a[i][j];
            int count = 0;
            for (int x = 0; x < rowCount; x++)
                for (int y = 0; y < colCount; y++)
                    if (a[x][y] == val) count++;
            if (count > 1 && val > maxDup)
                maxDup = val;
        }
}

int main()
{
    srand((unsigned)time(NULL));
    int rowCount, colCount;
    cout << "rowCount = "; cin >> rowCount;
    cout << "colCount = "; cin >> colCount;

    int Low = -21, High = 18;

    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    // Введення елементів
    InputRows(a, rowCount, colCount, 0);

    cout << "\nВведена матриця:\n";
    PrintRows(a, rowCount, colCount, 0);

    // Кількість рядків без нульових елементів
    int countRows = CountRowsNoZero(a, rowCount, colCount, 0);
    cout << "Кількість рядків без нульових елементів = " << countRows << endl;

    // Максимальне число, яке зустрічається більше одного разу
    int maxDup;
    MaxDuplicate(a, rowCount, colCount, maxDup);
    if (maxDup != INT_MIN)
        cout << "Максимальне число, яке зустрічається більше одного разу = " << maxDup << endl;
    else
        cout << "Повторюваних чисел немає\n";

    // Звільнення пам’яті
    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

