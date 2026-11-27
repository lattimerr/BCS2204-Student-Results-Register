#ifndef STUDENT_RESULTS_REGISTER_H
#define STUDENT_RESULTS_REGISTER_H

#include <cstddef>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

struct Student {
    std::string registrationNumber;
    std::string name;
    double mark{};
};

// A small owning dynamic array. It deliberately does not use an STL container.
template <typename T>
class DynamicArray {
public:
    DynamicArray() noexcept : data_(nullptr), size_(0), capacity_(0) {}

    ~DynamicArray() { delete[] data_; }

    DynamicArray(const DynamicArray& other)
        : data_(other.capacity_ ? new T[other.capacity_] : nullptr),
          size_(other.size_), capacity_(other.capacity_) {
        try {
            for (std::size_t i = 0; i < size_; ++i) data_[i] = other.data_[i];
        } catch (...) {
            delete[] data_;
            data_ = nullptr;
            size_ = capacity_ = 0;
            throw;
        }
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            DynamicArray copy(other);
            swap(copy);
        }
        return *this;
    }

    DynamicArray(DynamicArray&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = other.capacity_ = 0;
    }

    DynamicArray& operator=(DynamicArray&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;
            other.data_ = nullptr;
            other.size_ = other.capacity_ = 0;
        }
        return *this;
    }

    void swap(DynamicArray& other) noexcept {
        using std::swap;
        swap(data_, other.data_);
        swap(size_, other.size_);
        swap(capacity_, other.capacity_);
    }

    bool pushBack(const T& value) {
        if (size_ == capacity_) grow();
        data_[size_++] = value;
        return true;
    }

    bool removeAt(std::size_t index) {
        if (index >= size_) return false;
        for (std::size_t i = index; i + 1 < size_; ++i) data_[i] = data_[i + 1];
        --size_;
        return true;
    }

    bool tryGet(std::size_t index, T& output) const {
        if (index >= size_) return false;
        output = data_[index];
        return true;
    }

    T& at(std::size_t index) {
        if (index >= size_) throw std::out_of_range("DynamicArray index out of range");
        return data_[index];
    }
    const T& at(std::size_t index) const {
        if (index >= size_) throw std::out_of_range("DynamicArray index out of range");
        return data_[index];
    }

    T* data() noexcept { return data_; }
    const T* data() const noexcept { return data_; }
    std::size_t size() const noexcept { return size_; }
    std::size_t capacity() const noexcept { return capacity_; }
    bool empty() const noexcept { return size_ == 0; }

private:
    void grow() {
        const std::size_t newCapacity = capacity_ == 0 ? 1 : capacity_ * 2;
        T* newData = new T[newCapacity];
        try {
            for (std::size_t i = 0; i < size_; ++i) newData[i] = data_[i];
        } catch (...) {
            delete[] newData;
            throw;
        }
        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }

    T* data_;
    std::size_t size_;
    std::size_t capacity_;
};

template <typename T>
class StudentResultsRegister {
public:
    bool add(const T& student) {
        if (student.registrationNumber.empty() || student.name.empty() ||
            !std::isfinite(student.mark) || student.mark < 0.0 || student.mark > 100.0) return false;
        if (find(student.registrationNumber) != nullptr) return false;
        records_.pushBack(student);
        return true;
    }

    bool remove(const std::string& registrationNumber) {
        for (std::size_t i = 0; i < records_.size(); ++i) {
            if (records_.at(i).registrationNumber == registrationNumber)
                return records_.removeAt(i);
        }
        return false;
    }

    T* find(const std::string& registrationNumber) {
        for (std::size_t i = 0; i < records_.size(); ++i)
            if (records_.at(i).registrationNumber == registrationNumber) return &records_.at(i);
        return nullptr;
    }

    const T* find(const std::string& registrationNumber) const {
        for (std::size_t i = 0; i < records_.size(); ++i)
            if (records_.at(i).registrationNumber == registrationNumber) return &records_.at(i);
        return nullptr;
    }

    bool loadFromFile(const std::string& filename, std::size_t& loaded,
                      std::size_t& rejected) {
        std::ifstream input(filename);
        if (!input) return false;
        StudentResultsRegister<T> temporary;
        loaded = rejected = 0;
        std::string line;
        while (std::getline(input, line)) {
            if (line.empty()) continue;
            std::istringstream row(line);
            std::string reg, name, markText, extra;
            if (!std::getline(row, reg, ',') || !std::getline(row, name, ',') ||
                !std::getline(row, markText) || std::getline(row, extra, ',')) {
                ++rejected;
                continue;
            }
            try {
                std::size_t used = 0;
                const double mark = std::stod(markText, &used);
                if (used != markText.size() || !temporary.add(T{reg, name, mark})) {
                    ++rejected;
                } else {
                    ++loaded;
                }
            } catch (...) {
                ++rejected;
            }
        }
        if (input.bad()) return false;
        records_ = std::move(temporary.records_);
        return true;
    }

    bool saveToFile(const std::string& filename) const {
        std::ofstream output(filename);
        if (!output) return false;
        output << std::fixed << std::setprecision(2);
        for (std::size_t i = 0; i < records_.size(); ++i) {
            const T& s = records_.at(i);
            output << s.registrationNumber << ',' << s.name << ',' << s.mark << '\n';
        }
        return static_cast<bool>(output);
    }

    DynamicArray<T>& records() noexcept { return records_; }
    const DynamicArray<T>& records() const noexcept { return records_; }
    std::size_t size() const noexcept { return records_.size(); }
    bool empty() const noexcept { return records_.empty(); }

private:
    DynamicArray<T> records_;
};

// Comparator-based insertion sort. The comparator means "comes before".
template <typename T, typename Compare>
void insertionSort(T* items, std::size_t count, Compare comp) {
    if (items == nullptr) return;
    for (std::size_t i = 1; i < count; ++i) {
        T key = items[i];
        std::size_t j = i;
        while (j > 0 && comp(key, items[j - 1])) {
            items[j] = items[j - 1];
            --j;
        }
        items[j] = key;
    }
}

template <typename T, typename Compare>
void mergeSortRange(T* items, T* temporary, std::size_t first,
                    std::size_t last, Compare comp) {
    if (last - first <= 1) return;
    const std::size_t middle = first + (last - first) / 2;
    mergeSortRange(items, temporary, first, middle, comp);
    mergeSortRange(items, temporary, middle, last, comp);

    std::size_t left = first, right = middle, out = first;
    while (left < middle && right < last) {
        if (comp(items[right], items[left])) temporary[out++] = items[right++];
        else temporary[out++] = items[left++]; // left-first makes merge sort stable
    }
    while (left < middle) temporary[out++] = items[left++];
    while (right < last) temporary[out++] = items[right++];
    for (std::size_t i = first; i < last; ++i) items[i] = temporary[i];
}

template <typename T, typename Compare>
void mergeSort(T* items, std::size_t count, Compare comp) {
    if (items == nullptr || count < 2) return;
    T* temporary = new T[count];
    try {
        mergeSortRange(items, temporary, 0, count, comp);
    } catch (...) {
        delete[] temporary;
        throw;
    }
    delete[] temporary;
}

// Returns a matching index, or -1 if no matching key exists.
template <typename T, typename Key, typename KeyOf>
long long iterativeBinarySearch(const T* items, std::size_t count,
                                const Key& key, KeyOf keyOf) {
    if (items == nullptr || count == 0) return -1;
    std::size_t low = 0, high = count;
    while (low < high) {
        const std::size_t middle = low + (high - low) / 2;
        const auto current = keyOf(items[middle]);
        if (current == key) return static_cast<long long>(middle);
        if (current < key) low = middle + 1;
        else high = middle;
    }
    return -1;
}

#endif
