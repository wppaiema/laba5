// Автор: Шилов Никита Дмитриевич, КБ-251
// Шаблонный класс Matrix - двумерная матрица с одинаковым числом элементов в строках

#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>


template <typename T>
class Matrix {
private:
    T** data;       // двумерный массив элементов
    int rows;       // количество строк
    int cols;       // количество столбцов

public:
    // Конструктор: создаёт матрицу заданного размера, заполненную нулями
    Matrix(int rows, int cols);

    // Конструктор копирования
    Matrix(const Matrix<T>& other);

    // Деструктор
    ~Matrix();

    // Устанавливает значение элемента в позиции (i, j)
    void Set(int i, int j, T value);

    // Возвращает значение элемента в позиции (i, j)
    T Get(int i, int j) const;

    int GetRows() const;
    int GetCols() const;

    // Оператор сложения двух матриц
    Matrix<T> operator+(const Matrix<T>& other) const;

    // Оператор умножения двух матриц
    Matrix<T> operator*(const Matrix<T>& other) const;

    // Оператор присваивания
    Matrix<T>& operator=(const Matrix<T>& other);

    // Вывод матрицы в поток
    template <typename U>
    friend std::ostream& operator<<(std::ostream& out, const Matrix<U>& m);

    // Ввод матрицы из потока
    template <typename U>
    friend std::istream& operator>>(std::istream& in, Matrix<U>& m);
};

template <typename T>
Matrix<T>::Matrix(int rows, int cols) : rows(rows), cols(cols) {
    data = new T*[rows];
    for (int i = 0; i < rows; i++) {
        data[i] = new T[cols]();
    }
}

template <typename T>
Matrix<T>::Matrix(const Matrix<T>& other) : rows(other.rows), cols(other.cols) {
    data = new T*[rows];
    for (int i = 0; i < rows; i++) {
        data[i] = new T[cols];
        for (int j = 0; j < cols; j++)
            data[i][j] = other.data[i][j];
    }
}

template <typename T>
Matrix<T>::~Matrix() {
    for (int i = 0; i < rows; i++)
        delete[] data[i];
    delete[] data;
}

template <typename T>
void Matrix<T>::Set(int i, int j, T value) {
    if (i < 0 || i >= rows || j < 0 || j >= cols)
        throw std::out_of_range("Индекс выходит за пределы матрицы");
    data[i][j] = value;
}

template <typename T>
T Matrix<T>::Get(int i, int j) const {
    if (i < 0 || i >= rows || j < 0 || j >= cols)
        throw std::out_of_range("Индекс выходит за пределы матрицы");
    return data[i][j];
}

template <typename T>
int Matrix<T>::GetRows() const { return rows; }

template <typename T>
int Matrix<T>::GetCols() const { return cols; }

template <typename T>
Matrix<T> Matrix<T>::operator+(const Matrix<T>& other) const {
    if (rows != other.rows || cols != other.cols)
        throw std::invalid_argument("Размеры матриц не совпадают");
    Matrix<T> result(rows, cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            result.data[i][j] = data[i][j] + other.data[i][j];
    return result;
}

template <typename T>
Matrix<T> Matrix<T>::operator*(const Matrix<T>& other) const {
    if (cols != other.rows)
        throw std::invalid_argument("Число столбцов первой матрицы должно равняться числу строк второй");
    Matrix<T> result(rows, other.cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < other.cols; j++)
            for (int k = 0; k < cols; k++)
                result.data[i][j] = result.data[i][j] + data[i][k] * other.data[k][j];
    return result;
}

template <typename T>
Matrix<T>& Matrix<T>::operator=(const Matrix<T>& other) {
    if (this == &other) return *this;
    for (int i = 0; i < rows; i++)
        delete[] data[i];
    delete[] data;

    rows = other.rows;
    cols = other.cols;
    data = new T*[rows];
    for (int i = 0; i < rows; i++) {
        data[i] = new T[cols];
        for (int j = 0; j < cols; j++)
            data[i][j] = other.data[i][j];
    }
    return *this;
}

template <typename U>
std::ostream& operator<<(std::ostream& out, const Matrix<U>& m) {
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++)
            out << m.data[i][j] << " ";
        out << "\n";
    }
    return out;
}

template <typename U>
std::istream& operator>>(std::istream& in, Matrix<U>& m) {
    for (int i = 0; i < m.rows; i++)
        for (int j = 0; j < m.cols; j++)
            in >> m.data[i][j];
    return in;
}

#endif
