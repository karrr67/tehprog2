#include "TrainArray.h"
#include <iostream>
#include <stdexcept>
#include <cstring>

TrainArray::TrainArray() : data(nullptr), size_(0), capacity_(0) {
    std::cout << "[TrainArray] конструктор по умолчанию (size=0, capacity=0)\n";
}

TrainArray::TrainArray(int initialCapacity) : data(nullptr), size_(0), capacity_(0) {
    if (initialCapacity < 0)
        throw std::invalid_argument("TrainArray: начальная ёмкость не может быть отрицательной");
    if (initialCapacity > 0) {
        data = new TRAIN*[initialCapacity];
        capacity_ = initialCapacity;
    }
    std::cout << "[TrainArray] конструктор с параметрами (capacity=" << capacity_ << ")\n";
}

TrainArray::TrainArray(const TrainArray& other)
    : data(nullptr), size_(0), capacity_(other.capacity_) {
    if (capacity_ > 0)
        data = new TRAIN*[capacity_];
    for (int i = 0; i < other.size_; i++) {
        data[i] = new TRAIN(*other.data[i]);
    }
    size_ = other.size_;
    std::cout << "[TrainArray] конструктор копирования (size=" << size_
              << ", capacity=" << capacity_ << ")\n";
}

TrainArray::~TrainArray() {
    for (int i = 0; i < size_; i++)
        delete data[i];
    delete[] data;
    std::cout << "[TrainArray] деструктор (удалено объектов: " << size_ << ")\n";
}

TrainArray& TrainArray::operator=(const TrainArray& other) {
    if (this == &other) return *this;

    for (int i = 0; i < size_; i++)
        delete data[i];
    delete[] data;

    data = nullptr;
    size_ = 0;
    capacity_ = other.capacity_;
    if (capacity_ > 0)
        data = new TRAIN*[capacity_];
    for (int i = 0; i < other.size_; i++)
        data[i] = new TRAIN(*other.data[i]);
    size_ = other.size_;

    std::cout << "[TrainArray] operator= (size=" << size_ << ")\n";
    return *this;
}

void TrainArray::resize(int newCapacity) {
    if (newCapacity < size_)
        throw std::invalid_argument("TrainArray::resize: новая ёмкость меньше текущего размера");

    TRAIN** newData = nullptr;
    if (newCapacity > 0)
        newData = new TRAIN*[newCapacity];
    for (int i = 0; i < size_; i++)
        newData[i] = data[i];
    delete[] data;
    data = newData;
    capacity_ = newCapacity;
}

void TrainArray::add(const TRAIN& t, int pos) {
    if (pos < 0 || pos > size_)
        throw std::out_of_range("TrainArray::add: позиция вне диапазона [0..size]");

    if (size_ == capacity_) {
        int newCap = (capacity_ == 0) ? 1 : capacity_ * 2;
        resize(newCap);
    }

    for (int i = size_; i > pos; i--)
        data[i] = data[i - 1];

    data[pos] = new TRAIN(t);
    size_++;
}

void TrainArray::remove(int pos) {
    if (size_ == 0)
        throw std::out_of_range("TrainArray::remove: массив пуст");
    if (pos < 0 || pos >= size_)
        throw std::out_of_range("TrainArray::remove: позиция вне диапазона [0..size-1]");

    delete data[pos];
    for (int i = pos; i < size_ - 1; i++)
        data[i] = data[i + 1];
    size_--;
}

TRAIN& TrainArray::get(int pos) {
    if (pos < 0 || pos >= size_)
        throw std::out_of_range("TrainArray::get: позиция вне диапазона [0..size-1]");
    return *data[pos];
}

const TRAIN& TrainArray::get(int pos) const {
    if (pos < 0 || pos >= size_)
        throw std::out_of_range("TrainArray::get (const): позиция вне диапазона [0..size-1]");
    return *data[pos];
}

void TrainArray::set(int pos, const TRAIN& t) {
    if (pos < 0 || pos >= size_)
        throw std::out_of_range("TrainArray::set: позиция вне диапазона [0..size-1]");
    *data[pos] = t;
}

int TrainArray::findIndexById(int id) const {
    for (int i = 0; i < size_; i++) {
        if (data[i]->getId() == id)
            return i;
    }
    throw std::out_of_range("TrainArray::findIndexById: поезд с указанным id не найден");
}

int  TrainArray::size() const     { return size_; }
int  TrainArray::capacity() const { return capacity_; }
bool TrainArray::isEmpty() const  { return size_ == 0; }

void TrainArray::clear() {
    for (int i = 0; i < size_; i++)
        delete data[i];
    size_ = 0;
}

void TrainArray::sort() {
    for (int i = 1; i < size_; i++) {
        TRAIN* key = data[i];
        int j = i - 1;
        while (j >= 0 && *key < *data[j]) {
            data[j + 1] = data[j];
            j--;
        }
        data[j + 1] = key;
    }
}

int TrainArray::findByDestination(const char* dest) const {
    if (dest == nullptr)
        throw std::invalid_argument("TrainArray::findByDestination: пустой указатель");

    int found = 0;
    for (int i = 0; i < size_; i++) {
        if (std::strcmp(data[i]->getDestination(), dest) == 0) {
            data[i]->printInfo();
            found++;
        }
    }
    return found;
}

void TrainArray::printAll() const {
    if (size_ == 0) {
        std::cout << "  (список пуст)\n";
        return;
    }
    for (int i = 0; i < size_; i++)
        data[i]->printInfo();
}