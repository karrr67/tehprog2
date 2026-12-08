#include "quotes.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cstring>

void handleQuotesFromFile() {
    char filename[256];
    std::cout << "Введите имя файла: ";
    std::cin >> std::ws;
    std::cin.getline(filename, 256);
    if (filename[0] == '\0')
        throw std::invalid_argument("имя файла не может быть пустым");

    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open())
        throw std::runtime_error("не удалось открыть файл");

    file.seekg(0, std::ios::end);
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    if (size <= 0) {
        file.close();
        std::cout << "Цитат не найдено.\n";
        return;
    }

    char* buf = new char[static_cast<size_t>(size) + 1];
    file.read(buf, size);
    buf[size] = '\0';
    file.close();

    int len = static_cast<int>(std::strlen(buf));
    int count = 0;

    // идём по буферу, режем на строки и обрабатываем каждую отдельно
    int lineStart = 0;
    while (lineStart <= len) {
        // находим конец текущей строки
        int lineEnd = lineStart;
        while (lineEnd < len && buf[lineEnd] != '\n') lineEnd++;

        // собираем позиции кавычек на этой строке
        int* positions = new int[lineEnd - lineStart + 1];
        int posCount = 0;
        for (int k = lineStart; k < lineEnd; k++) {
            if (buf[k] == '"') {
                positions[posCount++] = k;
            }
        }

        // спариваем: (0,1), (2,3), ... — нечётная последняя игнорируется
        int pairEnd = posCount - (posCount % 2);
        for (int p = 0; p < pairEnd; p += 2) {
            int start = positions[p] + 1;
            int end   = positions[p + 1];

            // пропускаем пустые и состоящие только из пробельных символов
            bool hasText = false;
            for (int k = start; k < end; k++) {
                if (buf[k] != ' ' && buf[k] != '\t' && buf[k] != '\r') {
                    hasText = true;
                    break;
                }
            }
            if (!hasText) continue;

            std::ostringstream oss;
            oss << "Цитата " << (count + 1) << ": \"";
            for (int k = start; k < end; k++) oss << buf[k];
            oss << "\"";
            std::cout << oss.str() << "\n";

            count++;
        }

        delete[] positions;

        if (lineEnd >= len) break;
        lineStart = lineEnd + 1;
    }

    delete[] buf;

    if (count == 0)
        std::cout << "Цитат не найдено.\n";
    else
        std::cout << "Всего цитат: " << count << "\n";
}