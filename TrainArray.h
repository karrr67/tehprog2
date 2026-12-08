#ifndef TRAINARRAY_H
#define TRAINARRAY_H

#include "TRAIN.h"

class TrainArray {
public:
    TrainArray();
    TrainArray(int initialCapacity);
    TrainArray(const TrainArray& other);
    ~TrainArray();

    TrainArray& operator=(const TrainArray& other);

    void add(const TRAIN& t, int pos);
    void remove(int pos);
    TRAIN&       get(int pos);
    const TRAIN& get(int pos) const;
    void set(int pos, const TRAIN& t);

    int  findIndexById(int id) const;

    int  size() const;
    int  capacity() const;
    bool isEmpty() const;
    void clear();

    void sort();
    int  findByDestination(const char* dest) const;
    void printAll() const;

private:
    TRAIN** data;
    int     size_;
    int     capacity_;

    void resize(int newCapacity);
};

#endif