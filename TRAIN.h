#ifndef TRAIN_H
#define TRAIN_H

#include <iostream>

class TRAIN {
public:
    TRAIN();
    TRAIN(const char* dest, int number, int totalMinutes);
    TRAIN(const TRAIN& other);
    ~TRAIN();

    TRAIN& operator=(const TRAIN& other);

    void setDestination(const char* dest);
    const char* getDestination() const;

    void setTrainNumber(int number);
    int  getTrainNumber() const;

    void setDepartureTime(int totalMinutes);
    int  getDepartureTime() const;

    int  getId() const;

    friend std::ostream& operator<<(std::ostream& os, const TRAIN& t);
    friend std::istream& operator>>(std::istream& is, TRAIN& t);

    bool operator<(const TRAIN& other) const;

    void printInfo() const;

private:
    char* destination;
    int   trainNumber;
    int   departureTime;
    int   id;

    static int nextId;

    void copyString(const char* src);
};

#endif