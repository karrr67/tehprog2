#include <iostream>
#include <stdexcept>
#include "TrainArray.h"
#include "functions.h"
#include "quotes.h"

int main() {
    TrainArray arr;
    int choice = -1;

    while (choice != 0) {
        std::cout << "\n=== ГЛАВНОЕ МЕНЮ ===\n"
                  << "1. Работа с поездами\n"
                  << "2. Работа с цитатами из файла\n"
                  << "0. Выход\n"
                  << "Выбор: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка: введите число.\n";
            continue;
        }

        if (choice == 0) {
            std::cout << "Выход.\n";
            break;
        }
        if (choice == 2) {
            try {
                handleQuotesFromFile();
            } catch (const std::exception& e) {
                std::cout << "Ошибка: " << e.what() << "\n";
            }
            continue;
        }
        if (choice != 1) {
            std::cout << "Нет такого пункта.\n";
            continue;
        }

        int sub = -1;
        while (sub != 0) {
            printTrainMenu();
            if (!(std::cin >> sub)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Ошибка: введите число.\n";
                continue;
            }
            try {
                switch (sub) {
                    case 1: handleAddTrain(arr); break;
                    case 2: handleRemoveTrain(arr); break;
                    case 3: handleEditTrain(arr); break;
                    case 4: arr.printAll();      break;
                    case 5: handleFindByDestination(arr); break;
                    case 6: std::cout << "Поездов: " << arr.size()
                                      << ", ёмкость: " << arr.capacity() << "\n";
                            break;
                    case 0: break;
                    default: std::cout << "Нет такого пункта.\n";
                }
            } catch (const std::exception& e) {
                std::cout << "Ошибка: " << e.what() << "\n";
            }
        }
    }

    return 0;
}