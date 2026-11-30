#include "../include/DynamicArray.h"
#include <iostream>
#include <string>
#include <typeinfo>

int main() {
    try {
        //Оператор []
        DynamicArray<int> a(3);
        a[0] = 10;
        a[1] = 20;
        a[2] = 30;

        const DynamicArray<int>& constA = a;
        std::cout << "a[1] via operator[]: " << constA[1] << '\n';

        try {
            a[0] = 250;
        } catch (const std::invalid_argument& error) {
            std::cout << "Range check on a[0] = 250: " << error.what() << '\n';
        }

        try {
            std::cout << a[10] << '\n';
        } catch (const std::out_of_range& error) {
            std::cout << "Bounds check on a[10]: " << error.what() << '\n';
        }

        //Операторы == и !=
        DynamicArray<int> b(3);
        b[0] = 10;
        b[1] = 20;
        b[2] = 30;

        DynamicArray<int> c(3);
        c[0] = 10;
        c[1] = 25;
        c[2] = 30;

        std::cout << "a == b: " << (a == b) << ", a != b: " << (a != b) << '\n';
        std::cout << "a == c: " << (a == c) << ", a != c: " << (a != c) << "\n\n";

        //Операторы += и -=
        DynamicArray<int> shortArr(2);
        shortArr[0] = 5;
        shortArr[1] = 10;

        a += shortArr;
        std::cout << "After a += shortArr: " << a << '\n';

        a -= shortArr;
        std::cout << "After a -= shortArr: " << a << '\n';

        a += 5;
        std::cout << "After a += 5 (scalar): " << a << '\n';

        a -= 5;
        std::cout << "After a -= 5 (scalar): " << a << "\n\n";

        //Итераторы begin()/end()
        std::cout << "Range-based for (const auto&): ";
        for (const auto& x : a) {
            std::cout << x << ' ';
        }
        std::cout << '\n';

        for (auto& x : a) {
            x += 1;
        }
        std::cout << "After modifying via range-based for (auto& x : a): " << a << "\n\n";

        //Проверка работы с std::string
        DynamicArray<std::string> words(2);
        words[0] = "Hello";
        words[1] = "Part 4";
        std::cout << "String array: " << words << '\n';

    } catch (const std::bad_alloc& error) {
        std::cerr << "Memory allocation failed: " << error.what() << '\n';
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}