#include "TRAIN.h"
#include <cstring>
#include <stdexcept>
#include <iomanip>

int TRAIN::nextId = 1;

void TRAIN::copyString(const char* src) {
    if (src == nullptr) {
        destination = new char[1];
        destination[0] = '\0';
        return;
    }
    int len = 0;
    while (src[len] != '\0') len++;
    destination = new char[len + 1];
    for (int i = 0; i <= len; i++) destination[i] = src[i];
}

TRAIN::TRAIN() {
    destination = new char[1];
    destination[0] = '\0';
    trainNumber = 0;
    departureTime = 0;
    id = nextId++;
    std::cout << "[TRAIN] конструктор по умолчанию, id=" << id << "\n";
}

TRAIN::TRAIN(const char* dest, int number, int totalMinutes) {
    if (dest == nullptr || dest[0] == '\0')
        throw std::invalid_argument("TRAIN: название пункта назначения не может быть пустым");
    if (number <= 0)
        throw std::invalid_argument("TRAIN: номер поезда должен быть положительным");
    if (totalMinutes < 0 || totalMinutes > 1439)
        throw std::invalid_argument("TRAIN: время отправления вне диапазона [00:00..23:59]");

    id = nextId++;
    destination = nullptr;
    copyString(dest);
    trainNumber = number;
    departureTime = totalMinutes;

    std::cout << "[TRAIN] конструктор с параметрами, id=" << id << "\n";
}

TRAIN::TRAIN(const TRAIN& other) {
    id = nextId++;
    destination = nullptr;
    copyString(other.destination);
    trainNumber = other.trainNumber;
    departureTime = other.departureTime;
    std::cout << "[TRAIN] конструктор копирования, id=" << id
              << " (копия id=" << other.id << ")\n";
}

TRAIN::~TRAIN() {
    delete[] destination;
    std::cout << "[TRAIN] деструктор, id=" << id << "\n";
}

TRAIN& TRAIN::operator=(const TRAIN& other) {
    if (this == &other) return *this;
    delete[] destination;
    destination = nullptr;
    copyString(other.destination);
    trainNumber = other.trainNumber;
    departureTime = other.departureTime;
    std::cout << "[TRAIN] operator= (id=" << id
              << " <- id=" << other.id << ")\n";
    return *this;
}

void TRAIN::setDestination(const char* dest) {
    if (dest == nullptr || dest[0] == '\0')
        throw std::invalid_argument("TRAIN: название пункта назначения не может быть пустым");
    delete[] destination;
    destination = nullptr;
    copyString(dest);
}

const char* TRAIN::getDestination() const { return destination; }

void TRAIN::setTrainNumber(int number) {
    if (number <= 0)
        throw std::invalid_argument("TRAIN: номер поезда должен быть положительным");
    trainNumber = number;
}

int TRAIN::getTrainNumber() const { return trainNumber; }

void TRAIN::setDepartureTime(int totalMinutes) {
    if (totalMinutes < 0 || totalMinutes > 1439)
        throw std::invalid_argument("TRAIN: время отправления вне диапазона [00:00..23:59]");
    departureTime = totalMinutes;
}

int TRAIN::getDepartureTime() const { return departureTime; }

int TRAIN::getId() const { return id; }

std::ostream& operator<<(std::ostream& os, const TRAIN& t) {
    os << "Поезд #" << t.trainNumber
       << " | в " << t.destination
       << " | отправление "
       << std::setfill('0') << std::setw(2) << (t.departureTime / 60) << ":"
       << std::setw(2) << (t.departureTime % 60);
    return os;
}

std::istream& operator>>(std::istream& is, TRAIN& t) {
    char destBuf[256];
    int number;
    int h, m;

    std::cout << "Название пункта назначения: ";
    is >> std::ws;
    is.getline(destBuf, 256);
    std::cout << "Номер поезда: ";
    is >> number;
    std::cout << "Время отправления (HH MM): ";
    is >> h >> m;

    if (h < 0 || h > 23 || m < 0 || m > 59)
        throw std::invalid_argument("TRAIN: время должно быть в формате HH MM (0..23, 0..59)");

    t.setDestination(destBuf);
    t.setTrainNumber(number);
    t.setDepartureTime(h * 60 + m);
    return is;
}

bool TRAIN::operator<(const TRAIN& other) const {
    return departureTime < other.departureTime;
}

void TRAIN::printInfo() const {
    std::cout << "  [id=" << id << "] " << *this << "\n";
}