#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <cmath>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <typeinfo>
#include <utility>

template <typename T>
class DynamicArray {
private:
    T* data_;
    std::size_t size_;

    static void validateValue(const T& value) {
        if constexpr (std::is_integral_v<T>) {
            const long double number = static_cast<long double>(value);
            if (number < -100.0L || number > 100.0L) {
                throw std::invalid_argument("Integer array elements must be in range [-100, 100]");
            }
        }
    }

public:
    class ElementProxy {
    private:
        DynamicArray& array_;
        std::size_t index_;

    public:
        ElementProxy(DynamicArray& array, std::size_t index)
            : array_(array), index_(index) {}

        ElementProxy& operator=(const T& value) {
            array_.set(index_, value);
            return *this;
        }

        ElementProxy& operator=(const ElementProxy& other) {
            if (this != &other) {
                array_.set(index_, static_cast<T>(other));
            }
            return *this;
        }

        operator T&() {
            return array_.data_[index_];
        }

        operator const T&() const {
            return array_.data_[index_];
        }

        template <typename U = T>
        auto operator+=(const U& rhs) -> decltype(std::declval<T&>() += rhs, *this) {
            const T updated = static_cast<T>(array_.data_[index_] + rhs);
            array_.set(index_, updated);
            return *this;
        }

        template <typename U = T>
        auto operator-=(const U& rhs) -> decltype(std::declval<T&>() -= rhs, *this) {
            const T updated = static_cast<T>(array_.data_[index_] - rhs);
            array_.set(index_, updated);
            return *this;
        }
    };

    using iterator = T*;
    using const_iterator = const T*;

    explicit DynamicArray(std::size_t size = 0)
        : data_(size == 0 ? nullptr : new T[size]{}), size_(size) {
    }

    // Такой же как в части 4
    DynamicArray(const DynamicArray& other): data_(nullptr), size_(other.size_) {
        std::unique_ptr<T[]> newData(other.size_ == 0 ? nullptr : new T[other.size_]);

        for (std::size_t i = 0; i < size_; ++i) {
            newData[i] = other.data_[i];
        }
        data_ = newData.release();
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) {
            return *this;
        }

        std::unique_ptr<T[]> newData(
            other.size_ == 0 ? nullptr : new T[other.size_]
        );

        for (std::size_t i = 0; i < other.size_; ++i) {
            newData[i] = other.data_[i];
        }

        delete[] data_;
        data_ = newData.release();
        size_ = other.size_;
        return *this;
    }

    // Move-конструктор добавлен
    DynamicArray(DynamicArray&& other) noexcept
        : data_(other.data_), size_(other.size_) {
        other.data_ = nullptr;
        other.size_ = 0;
    }

    // Move-оператор присваивания добавлен
    DynamicArray& operator=(DynamicArray&& other) noexcept {
        if (this == &other) {
            return *this;
        }

        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;

        other.data_ = nullptr;
        other.size_ = 0;
        return *this;
    }

    ~DynamicArray() {
        delete[] data_;
    }

    std::size_t size() const noexcept {
        return size_;
    }

    const T* data() const noexcept {
        return data_;
    }

    void set(std::size_t index, const T& value) {
        if (index >= size_) {
            throw std::out_of_range("DynamicArray index is out of range");
        }

        validateValue(value);
        data_[index] = value;
    }

    T get(std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("DynamicArray index is out of range");
        }

        return data_[index];
    }

    ElementProxy operator[](std::size_t index) {
        if (index >= size_) {
            throw std::out_of_range("DynamicArray index is out of range");
        }
        return ElementProxy(*this, index);
    }

    const T& operator[](std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("DynamicArray index is out of range");
        }
        return data_[index];
    }

    bool operator==(const DynamicArray& other) const {
        if (size_ != other.size_) {
            return false;
        }
        for (std::size_t i = 0; i < size_; ++i) {
            if (!(data_[i] == other.data_[i])) {
                return false;
            }
        }
        return true;
    }

    bool operator!=(const DynamicArray& other) const {
        return !(*this == other);
    }

    DynamicArray& operator+=(const DynamicArray& other) {
        for (std::size_t i = 0; i < size_; ++i) {
            const T rhs = (i < other.size_) ? other.data_[i] : T{};
            const T result = static_cast<T>(data_[i] + rhs);
            validateValue(result);
            data_[i] = result;
        }
        return *this;
    }

    DynamicArray& operator-=(const DynamicArray& other) {
        for (std::size_t i = 0; i < size_; ++i) {
            const T rhs = (i < other.size_) ? other.data_[i] : T{};
            const T result = static_cast<T>(data_[i] - rhs);
            validateValue(result);
            data_[i] = result;
        }
        return *this;
    }

    template <typename Scalar>
    DynamicArray& operator+=(const Scalar& scalar) {
        for (std::size_t i = 0; i < size_; ++i) {
            const T result = static_cast<T>(data_[i] + scalar);
            validateValue(result);
            data_[i] = result;
        }
        return *this;
    }

    template <typename Scalar>
    DynamicArray& operator-=(const Scalar& scalar) {
        for (std::size_t i = 0; i < size_; ++i) {
            const T result = static_cast<T>(data_[i] - scalar);
            validateValue(result);
            data_[i] = result;
        }
        return *this;
    }

    iterator begin() noexcept {
        return data_;
    }

    iterator end() noexcept {
        return data_ + size_;
    }

    const_iterator begin() const noexcept {
        return data_;
    }

    const_iterator end() const noexcept {
        return data_ + size_;
    }

    const_iterator cbegin() const noexcept {
        return data_;
    }

    const_iterator cend() const noexcept {
        return data_ + size_;
    }

    void print() const {
        std::cout << *this;
    }

    void append(const T& value) {
        validateValue(value);
        std::unique_ptr<T[]> newData(new T[size_ + 1]{});
        for (std::size_t i = 0; i < size_; ++i) {
            newData[i] = data_[i];
        }
        newData[size_] = value;

        delete[] data_;
        data_ = newData.release();
        ++size_;
    }

    void add(const DynamicArray& other) {
        if (size_ != other.size_) {
            throw std::invalid_argument(
                "Arrays must have the same size for addition"
            );
        }
        for (std::size_t i = 0; i < size_; ++i) {
            const T result = data_[i] + other.data_[i];
            validateValue(result);
            data_[i] = result;
        }
    }

    void subtract(const DynamicArray& other) {
        if (size_ != other.size_) {
            throw std::invalid_argument(
                "Arrays must have the same size for subtraction"
            );
        }
        for (std::size_t i = 0; i < size_; ++i) {
            const T result = data_[i] - other.data_[i];
            validateValue(result);
            data_[i] = result;
        }
    }

    double distance(const DynamicArray& other) const {
        if constexpr (!std::is_arithmetic_v<T>) {
            throw std::bad_typeid();
        } else {
            if (size_ != other.size_) {
                throw std::invalid_argument(
                    "Arrays must have the same size to calculate distance"
                );
            }

            long double sum = 0.0L;
            for (std::size_t i = 0; i < size_; ++i) {
                const long double difference = static_cast<long double>(data_[i]) - static_cast<long double>(other.data_[i]);
                sum += difference * difference;
            }
            return static_cast<double>(std::sqrt(sum));
        }
    }

    friend std::ostream& operator<<(std::ostream& output, const DynamicArray& array) {
        output << '[';
        for (std::size_t i = 0; i < array.size_; ++i) {
            if (i > 0) {
                output << ", ";
            }
            output << array.data_[i];
        }
        output << ']';
        return output;
    }
};

#endif