// Автор: Шилов Никита Дмитриевич, КБ-251
// Шаблонный класс Polynomial - многочлен от одной переменной
// Коэффициенты хранятся в порядке возрастания степени (индекс = степень)

#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H

#include <iostream>
#include <vector>


template <typename T = int>
class Polynomial {
private:
    std::vector<T> coeffs; // coeffs[i] - коэффициент при x^i

public:
    // Конструктор по вектору коэффициентов (от младшей степени к старшей)
    Polynomial(const std::vector<T>& coefficients);

    // Конструктор по одному коэффициенту (многочлен нулевой степени)
    Polynomial(T scalar = T());

    // Степень многочлена
    int Degree() const;

    // Коэффициент при степени n (если n > степени - возвращает 0)
    T operator[](int n) const;

    // Вычисление значения многочлена в точке x
    T operator()(T x) const;

    // Операторы сравнения
    bool operator==(const Polynomial<T>& other) const;
    bool operator!=(const Polynomial<T>& other) const;

    // Сравнение со скаляром
    bool operator==(const T& scalar) const;
    bool operator!=(const T& scalar) const;

    // Арифметические операторы
    Polynomial<T> operator+(const Polynomial<T>& other) const;
    Polynomial<T> operator-(const Polynomial<T>& other) const;
    Polynomial<T> operator*(const Polynomial<T>& other) const;

    Polynomial<T> operator+(const T& scalar) const;
    Polynomial<T> operator-(const T& scalar) const;
    Polynomial<T> operator*(const T& scalar) const;

    Polynomial<T>& operator+=(const Polynomial<T>& other);
    Polynomial<T>& operator*=(const Polynomial<T>& other);

    Polynomial<T>& operator+=(const T& scalar);
    Polynomial<T>& operator*=(const T& scalar);

    // Вывод в поток (от старшей степени к младшей)
    template <typename U>
    friend std::ostream& operator<<(std::ostream& out, const Polynomial<U>& p);

private:
    // Убирает лишние нули в конце вектора коэффициентов
    void trim();
};

template <typename T>
void Polynomial<T>::trim() {
    while (coeffs.size() > 1 && coeffs.back() == T())
        coeffs.pop_back();
}

template <typename T>
Polynomial<T>::Polynomial(const std::vector<T>& coefficients) : coeffs(coefficients) {
    if (coeffs.empty()) coeffs.push_back(T());
    trim();
}

template <typename T>
Polynomial<T>::Polynomial(T scalar) {
    coeffs.push_back(scalar);
}

template <typename T>
int Polynomial<T>::Degree() const {
    return (int)coeffs.size() - 1;
}

template <typename T>
T Polynomial<T>::operator[](int n) const {
    if (n < 0 || n >= (int)coeffs.size()) return T();
    return coeffs[n];
}

template <typename T>
T Polynomial<T>::operator()(T x) const {
    // Схема Горнера для эффективного вычисления
    T result = coeffs.back();
    for (int i = (int)coeffs.size() - 2; i >= 0; i--)
        result = result * x + coeffs[i];
    return result;
}

template <typename T>
bool Polynomial<T>::operator==(const Polynomial<T>& other) const {
    return coeffs == other.coeffs;
}

template <typename T>
bool Polynomial<T>::operator!=(const Polynomial<T>& other) const {
    return !(*this == other);
}

template <typename T>
bool Polynomial<T>::operator==(const T& scalar) const {
    return *this == Polynomial<T>(scalar);
}

template <typename T>
bool Polynomial<T>::operator!=(const T& scalar) const {
    return !(*this == scalar);
}

template <typename T>
Polynomial<T> Polynomial<T>::operator+(const Polynomial<T>& other) const {
    int maxSize = std::max(coeffs.size(), other.coeffs.size());
    std::vector<T> result(maxSize, T());
    for (int i = 0; i < (int)coeffs.size(); i++) result[i] = result[i] + coeffs[i];
    for (int i = 0; i < (int)other.coeffs.size(); i++) result[i] = result[i] + other.coeffs[i];
    return Polynomial<T>(result);
}

template <typename T>
Polynomial<T> Polynomial<T>::operator-(const Polynomial<T>& other) const {
    int maxSize = std::max(coeffs.size(), other.coeffs.size());
    std::vector<T> result(maxSize, T());
    for (int i = 0; i < (int)coeffs.size(); i++) result[i] = result[i] + coeffs[i];
    for (int i = 0; i < (int)other.coeffs.size(); i++) result[i] = result[i] - other.coeffs[i];
    return Polynomial<T>(result);
}

template <typename T>
Polynomial<T> Polynomial<T>::operator*(const Polynomial<T>& other) const {
    int newSize = (int)coeffs.size() + (int)other.coeffs.size() - 1;
    std::vector<T> result(newSize, T());
    for (int i = 0; i < (int)coeffs.size(); i++)
        for (int j = 0; j < (int)other.coeffs.size(); j++)
            result[i + j] = result[i + j] + coeffs[i] * other.coeffs[j];
    return Polynomial<T>(result);
}

template <typename T>
Polynomial<T> Polynomial<T>::operator+(const T& scalar) const {
    return *this + Polynomial<T>(scalar);
}

template <typename T>
Polynomial<T> Polynomial<T>::operator-(const T& scalar) const {
    return *this - Polynomial<T>(scalar);
}

template <typename T>
Polynomial<T> Polynomial<T>::operator*(const T& scalar) const {
    return *this * Polynomial<T>(scalar);
}

template <typename T>
Polynomial<T>& Polynomial<T>::operator+=(const Polynomial<T>& other) {
    *this = *this + other;
    return *this;
}

template <typename T>
Polynomial<T>& Polynomial<T>::operator*=(const Polynomial<T>& other) {
    *this = *this * other;
    return *this;
}

template <typename T>
Polynomial<T>& Polynomial<T>::operator+=(const T& scalar) {
    *this = *this + scalar;
    return *this;
}

template <typename T>
Polynomial<T>& Polynomial<T>::operator*=(const T& scalar) {
    *this = *this * scalar;
    return *this;
}

template <typename U>
std::ostream& operator<<(std::ostream& out, const Polynomial<U>& p) {
    // Выводим коэффициенты от старшей степени к младшей
    for (int i = p.Degree(); i >= 0; i--) {
        out << p.coeffs[i];
        if (i > 0) out << " ";
    }
    return out;
}

#endif
