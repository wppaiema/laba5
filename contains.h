// Автор: Шилов Никита Дмитриевич, КБ-251
// Шаблонная функция contains - проверяет наличие элемента в динамическом массиве

#ifndef CONTAINS_H
#define CONTAINS_H

// Возвращает true если элемент найден в массиве, иначе false
template <typename T>
bool contains(T element, T* arr, int size) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == element)
            return true;
    }
    return false;
}

#endif
