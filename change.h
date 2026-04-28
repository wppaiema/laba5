// Автор: Шилов Никита Дмитриевич, КБ-251
// Шаблонная функция change - меняет местами два элемента в динамическом массиве

#ifndef CHANGE_H
#define CHANGE_H

#include <iostream>
#include "contains.h"

// Меняет местами элементы a и b в массиве arr размером size
// Если хотя бы одного элемента нет - выводит ошибку и возвращает false
template <typename T>
bool change(T a, T b, T* arr, int size) {
    if (!contains(a, arr, size) || !contains(b, arr, size)) {
        std::cout << "Ошибка: один или оба элемента не найдены в массиве." << std::endl;
        return false;
    }

    // Находим индексы элементов и меняем их местами
    int indexA = -1, indexB = -1;
    for (int i = 0; i < size; i++) {
        if (arr[i] == a && indexA == -1) indexA = i;
        if (arr[i] == b && indexB == -1) indexB = i;
    }

    T temp = arr[indexA];
    arr[indexA] = arr[indexB];
    arr[indexB] = temp;

    std::cout << "Обмен выполнен успешно." << std::endl;
    return true;
}

#endif
