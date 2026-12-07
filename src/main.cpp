#include "../include/DynamicArray.h"
#include <iostream>
#include <utility>
#include <vector>

//Принимает массив по значению (вызывает copy или move конструктор)
void consumeByValue(DynamicArray<int> arr, const char* label) {
    std::cout << label << " -> inside function: " << arr << ", size = " << arr.size() << ", buffer address = " << static_cast<const void*>(arr.data()) << '\n';
}

int main() {
    try {
        //Проверка копирующего operator=, цепочечного присваивания и самоприсваивания
        DynamicArray<int> original(3);
        original[0] = 10;
        original[1] = 20;
        original[2] = 30;

        DynamicArray<int> copy1;
        DynamicArray<int> copy2;
        copy2 = copy1 = original; // цепочечное присваивание

        //Самоприсваивание
        DynamicArray<int>& selfRef = copy1;
        copy1 = selfRef;

        std::cout << "Original: " << original << ", buffer = " << static_cast<const void*>(original.data()) << '\n';
        std::cout << "Copy1 (after chain & self-assign): " << copy1 << ", buffer = " << static_cast<const void*>(copy1.data()) << "\n\n";

        //Передача в функцию по значению: до и после move
        std::cout << "=== Passing to function by value ===\n";
        std::cout << "Before copy call: original = " << original << ", buffer = " << static_cast<const void*>(original.data()) << '\n';
        consumeByValue(original, "Copy (without std::move)");
        std::cout << "After copy call: original = " << original << ", size = " << original.size() << ", buffer = " << static_cast<const void*>(original.data()) << "\n\n";

        consumeByValue(std::move(original), "Move (with std::move)");
        std::cout << "After move call: original = " << original << ", size = " << original.size() << ", buffer = " << static_cast<const void*>(original.data()) << "\n\n";

        //Передача в vector: до и после move
        std::cout << "=== Inserting into std::vector ===\n";
        DynamicArray<int> item(3);
        item[0] = 5;
        item[1] = 15;
        item[2] = 25;

        std::vector<DynamicArray<int>> storage;
        storage.reserve(2);

        std::cout << "Item before push_back: " << item << ", buffer = " << static_cast<const void*>(item.data()) << '\n';

        //Без
        storage.push_back(item);
        std::cout << "After copy push_back: item = " << item << ", item buffer = " << static_cast<const void*>(item.data()) << ", vector[0] buffer = " << static_cast<const void*>(storage[0].data()) << '\n';

        //С
        storage.push_back(std::move(item));
        std::cout << "After move push_back: item = " << item << ", size = " << item.size() << ", item buffer = " << static_cast<const void*>(item.data()) << ", vector[1] buffer = " << static_cast<const void*>(storage[1].data()) << "\n\n";

        //Проверка move-оператора
        DynamicArray<int> target(2);
        target[0] = 1;
        target[1] = 2;

        DynamicArray<int> source(3);
        source[0] = 7;
        source[1] = 8;
        source[2] = 9;

        const void* sourceAddrBefore = source.data();
        target = std::move(source);

        DynamicArray<int>& targetRef = target;
        target = std::move(targetRef); //самоперемещение

        std::cout << "After move assignment: target = " << target << ", buffer = " << static_cast<const void*>(target.data()) << " (was " << sourceAddrBefore << ")\n";
        std::cout << "Moved-from source: source = " << source << ", size = " << source.size() << ", buffer = " << static_cast<const void*>(source.data()) << '\n';

    } catch (const std::bad_alloc& error) {
        std::cerr << "Memory allocation failed: " << error.what() << '\n';
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}