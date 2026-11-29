#include "../include/DynamicArray.h"
#include <iostream>
#include <string>
#include <typeinfo>

int main() {
    try {
        // Числовые массивы: демонстрация шаблона, set/get, append, сложения, вычитания, оператора вывода и евклидово расстояния
        DynamicArray<int> a(3);
        DynamicArray<int> b(3);

        a.set(0, 10);
        a.set(1, 20);
        a.set(2, 30);

        b.set(0, 1);
        b.set(1, 2);
        b.set(2, 3);

        std::cout << "Integer array A: " << a << '\n';
        std::cout << "Integer array B: " << b << '\n';
        std::cout << "A[1] = " << a.get(1) << '\n';

        const double distance = a.distance(b);
        std::cout << "Euclidean distance: " << distance << "\n\n";

        DynamicArray<int> sum(a);
        sum.add(b);
        std::cout << "A + B = " << sum << '\n';

        DynamicArray<int> difference(a);
        difference.subtract(b);
        std::cout << "A - B = " << difference << '\n';

        a.append(40);
        std::cout << "A after append(40): " << a << "\n\n";

        // Шаблонный класс со строками
        DynamicArray<std::string> words(2);
        words.set(0, "Hello");
        words.set(1, "templates");

        std::cout << "String array: " << words << '\n';

        // Для типа distance выбрасывает std::bad_typeid
        try {
            DynamicArray<std::string> otherWords(2);
            otherWords.set(0, "C++");
            otherWords.set(1, "arrays");
            std::cout << words.distance(otherWords) << '\n';
        } catch (const std::bad_typeid& error) {
            std::cout << "Distance is not available for non-numeric types: "
                      << error.what() << '\n';
        }

        // Проверка диапазона целочисленных значений
        try {
            a.set(0, 150);
        } catch (const std::invalid_argument& error) {
            std::cout << "Invalid integer value: " << error.what() << '\n';
        }

        // Проверка одинакового размера массивов
        try {
            DynamicArray<int> differentSize(2);
            std::cout << a.distance(differentSize) << '\n';
        } catch (const std::invalid_argument& error) {
            std::cout << "Different array sizes: " << error.what() << '\n';
        }

    } catch (const std::bad_alloc& error) {
        std::cerr << "Memory allocation failed: " << error.what() << '\n';
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
