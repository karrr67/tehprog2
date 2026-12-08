#include "functions.h"
#include <iostream>
#include <stdexcept>

static int readInt(const char* prompt) {
    int value;
    std::cout << prompt;
    std::cin >> value;
    if (!std::cin) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        throw std::invalid_argument("ожидалось целое число");
    }
    return value;
}

void printTrainMenu() {
    std::cout << "\n=== МЕНЮ: ПОЕЗДА ===\n"
              << "1. Добавить поезд\n"
              << "2. Удалить поезд\n"
              << "3. Редактировать поезд\n"
              << "4. Вывести все поезд\n"
              << "5. Найти поезда по пункту назначения\n"
              << "6. Показать количество / ёмкость\n"
              << "0. Назад\n"
              << "Выбор: ";
}

void handleAddTrain(TrainArray& arr) {
    TRAIN t;
    if (!(std::cin >> t)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        throw std::invalid_argument("некорректный ввод данных поезда");
    }
    arr.add(t, arr.size());
    arr.sort();
    std::cout << "Поезд добавлен.\n";
}

void handleRemoveTrain(TrainArray& arr) {
    if (arr.isEmpty()) {
        std::cout << "Список пуст, удалять нечего.\n";
        return;
    }
    int id = readInt("id поезда для удаления ");
    int pos = arr.findIndexById(id);
    arr.remove(pos);
    std::cout << "Поезд с id=" << id << " удалён.\n";
}

void handleEditTrain(TrainArray& arr) {
    if (arr.isEmpty()) {
        std::cout << "Список пуст, редактировать нечего.\n";
        return;
    }
    int id = readInt("id поезда для редактирования ");
    int pos = arr.findIndexById(id);
    TRAIN& t = arr.get(pos);
    std::cout << "Текущая запись: " << t << "\n";

    std::cout << "Какое поле менять?\n"
              << "1. Пункт назначения\n"
              << "2. Номер поезда\n"
              << "3. Время отправления\n"
              << "0. Отмена\n";
    int field = readInt("Выбор: ");

    if (field == 0) {
        std::cout << "Отменено.\n";
        return;
    }

    if (field == 1) {
        char buf[256];
        std::cout << "Новое название: ";
        std::cin >> std::ws;
        std::cin.getline(buf, 256);
        t.setDestination(buf);
    } else if (field == 2) {
        int num = readInt("Новый номер поезда: ");
        t.setTrainNumber(num);
    } else if (field == 3) {
        int h = readInt("Часы (0..23): ");
        int m = readInt("Минуты (0..59): ");
        if (h < 0 || h > 23 || m < 0 || m > 59)
            throw std::invalid_argument("время вне диапазона [00:00..23:59]");
        t.setDepartureTime(h * 60 + m);
    } else {
        throw std::invalid_argument("неверный номер поля");
    }

    arr.sort();
    std::cout << "Запись обновлена: " << t << "\n";
}

void handleFindByDestination(const TrainArray& arr) {
    char buf[256];
    std::cout << "Введите пункт назначения: ";
    std::cin >> std::ws;
    std::cin.getline(buf, 256);

    int found = arr.findByDestination(buf);
    if (found == 0)
        std::cout << "Поездов в пункт \"" << buf << "\" не найдено.\n";
    else
        std::cout << "Всего найдено: " << found << "\n";
}