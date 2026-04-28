// Автор: Шилов Никита Дмитриевич, КБ-251
// Тема: ООП на C++: шаблоны
// Программа демонстрирует работу шаблонных функций contains, change,
// шаблонного класса Matrix и шаблонного класса Polynomial
// Вход: данные вводятся с клавиатуры
// Выход: результаты выводятся на экран

#include <iostream>
#include <string>
#include <vector>
#include <windows.h>
#include "contains.h"
#include "change.h"
#include "Matrix.h"
#include "Polynomial.h"

// Тест функции contains на трёх типах
void testContains() {
    std::cout << "\nЗадание 1\n";

    // Тест на int
    int size1 = 5;
    int* arr1 = new int[size1]{10, 20, 30, 40, 50};
    std::cout << "Массив int: 10 20 30 40 50\n";
    std::cout << "contains(30): " << (contains(30, arr1, size1) ? "true" : "false") << "\n";
    std::cout << "contains(99): " << (contains(99, arr1, size1) ? "true" : "false") << "\n";
    delete[] arr1;

    // Тест на double
    int size2 = 4;
    double* arr2 = new double[size2]{1.1, 2.2, 3.3, 4.4};
    std::cout << "\nМассив double: 1.1 2.2 3.3 4.4\n";
    std::cout << "contains(2.2): " << (contains(2.2, arr2, size2) ? "true" : "false") << "\n";
    std::cout << "contains(5.5): " << (contains(5.5, arr2, size2) ? "true" : "false") << "\n";
    delete[] arr2;

    // Тест на string
    int size3 = 3;
    std::string* arr3 = new std::string[size3]{"apple", "banana", "cherry"};
    std::cout << "\nМассив string: apple banana cherry\n";
    std::cout << "contains(\"banana\"): " << (contains(std::string("banana"), arr3, size3) ? "true" : "false") << "\n";
    std::cout << "contains(\"grape\"): " << (contains(std::string("grape"), arr3, size3) ? "true" : "false") << "\n";
    delete[] arr3;
}

// Тест функции change на трёх типах
void testChange() {
    std::cout << "\nЗадание 2\n";

    // Тест на int
    int size1 = 5;
    int* arr1 = new int[size1]{1, 2, 3, 4, 5};
    std::cout << "Массив int до: 1 2 3 4 5\n";
    change(2, 4, arr1, size1);
    std::cout << "Массив int после обмена 2 и 4: ";
    for (int i = 0; i < size1; i++) std::cout << arr1[i] << " ";
    std::cout << "\n";
    std::cout << "Попытка обменять 2 и 99:\n";
    change(2, 99, arr1, size1);
    delete[] arr1;

    // Тест на double
    int size2 = 3;
    double* arr2 = new double[size2]{1.5, 2.5, 3.5};
    std::cout << "\nМассив double до: 1.5 2.5 3.5\n";
    change(1.5, 3.5, arr2, size2);
    std::cout << "Массив double после обмена 1.5 и 3.5: ";
    for (int i = 0; i < size2; i++) std::cout << arr2[i] << " ";
    std::cout << "\n";
    delete[] arr2;

    // Тест на string
    int size3 = 3;
    std::string* arr3 = new std::string[size3]{"one", "two", "three"};
    std::cout << "\nМассив string до: one two three\n";
    change(std::string("one"), std::string("three"), arr3, size3);
    std::cout << "Массив string после обмена \"one\" и \"three\": ";
    for (int i = 0; i < size3; i++) std::cout << arr3[i] << " ";
    std::cout << "\n";
    delete[] arr3;
}

// Тест класса Matrix на int и string
void testMatrix() {
    std::cout << "\nЗадание 3\n";

    // Тест на int
    Matrix<int> m1(2, 2);
    m1.Set(0, 0, 1); m1.Set(0, 1, 2);
    m1.Set(1, 0, 3); m1.Set(1, 1, 4);

    Matrix<int> m2(2, 2);
    m2.Set(0, 0, 5); m2.Set(0, 1, 6);
    m2.Set(1, 0, 7); m2.Set(1, 1, 8);

    std::cout << "Матрица m1 (int):\n" << m1;
    std::cout << "Матрица m2 (int):\n" << m2;
    std::cout << "m1 + m2:\n" << (m1 + m2);
    std::cout << "m1 * m2:\n" << (m1 * m2);
    std::cout << "Get(0,1) из m1: " << m1.Get(0, 1) << "\n";

    // Тест на string (сложение = конкатенация строк)
    Matrix<std::string> ms1(2, 2);
    ms1.Set(0, 0, "a"); ms1.Set(0, 1, "b");
    ms1.Set(1, 0, "c"); ms1.Set(1, 1, "d");

    Matrix<std::string> ms2(2, 2);
    ms2.Set(0, 0, "1"); ms2.Set(0, 1, "2");
    ms2.Set(1, 0, "3"); ms2.Set(1, 1, "4");

    std::cout << "\nМатрица ms1 (string):\n" << ms1;
    std::cout << "Матрица ms2 (string):\n" << ms2;
    std::cout << "ms1 + ms2 (конкатенация строк):\n" << (ms1 + ms2);
}

// Тест класса Polynomial на int и double
void testPolynomial() {
    std::cout << "\nЗадание 4\n";

    // p1 = 1 + 2x + 3x^2
    Polynomial<int> p1(std::vector<int>{1, 2, 3});
    // p2 = 4 + 5x
    Polynomial<int> p2(std::vector<int>{4, 5});

    std::cout << "p1 (от старшей к младшей): " << p1 << "\n";
    std::cout << "p2: " << p2 << "\n";
    std::cout << "Степень p1: " << p1.Degree() << "\n";
    std::cout << "p1[2] (коэффициент при x^2): " << p1[2] << "\n";
    std::cout << "p1[5] (степень больше максимальной): " << p1[5] << "\n";
    std::cout << "p1(2) (значение в точке x=2): " << p1(2) << "\n";
    std::cout << "p1 + p2: " << (p1 + p2) << "\n";
    std::cout << "p1 - p2: " << (p1 - p2) << "\n";
    std::cout << "p1 * p2: " << (p1 * p2) << "\n";
    std::cout << "p1 + 10 (скаляр): " << (p1 + 10) << "\n";
    std::cout << "p1 * 2 (скаляр): " << (p1 * 2) << "\n";
    std::cout << "p1 == p1: " << (p1 == p1 ? "true" : "false") << "\n";
    std::cout << "p1 != p2: " << (p1 != p2 ? "true" : "false") << "\n";

    // Тест на double
    Polynomial<double> pd(std::vector<double>{1.0, 0.0, 2.5});
    std::cout << "\nPolynomial<double>: " << pd << "\n";
    std::cout << "pd(1.0): " << pd(1.0) << "\n";
}

int main() {
    system("chcp 65001");

    testContains();
    testChange();
    testMatrix();
    testPolynomial();

    return 0;
}
