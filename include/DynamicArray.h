#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <cstddef>
#include <cmath>
#include <iostream>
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
    explicit DynamicArray(std::size_t size = 0)
        : data_(size == 0 ? nullptr : new T[size]{}), size_(size) {
    }

    DynamicArray(const DynamicArray& other):
    data_(nullptr), size_(other.size_) {
        std::unique_ptr<T[]> newData(other.size_ == 0 ? nullptr : new T[other.size_]);

        for (std::size_t i = 0; i < size_; ++i) {
            newData[i] = other.data_[i];
        }
        data_ = newData.release();
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            std::unique_ptr<T[]> newData(
                other.size_ == 0 ? nullptr : new T[other.size_]
            );

            for (std::size_t i = 0; i < other.size_; ++i) {
                newData[i] = other.data_[i];
            }

            delete[] data_;
            data_ = newData.release();
            size_ = other.size_;
        }
        return *this;
    }

    ~DynamicArray() {
        delete[] data_;
    }

    std::size_t size() const noexcept {
        return size_;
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
