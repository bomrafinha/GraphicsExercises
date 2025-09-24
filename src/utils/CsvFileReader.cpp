#include "CsvFileReader.h"
#include <iostream>

std::vector<std::string> CsvFileReader::readAllLines(const std::string& filePath) {
    std::vector<std::string> lines;
    std::ifstream file(filePath);

    if (!file.is_open()) {
        std::cerr << "Erro: Nao foi possivel abrir o arquivo CSV: " << filePath << std::endl;
        return lines;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            lines.push_back(line);
        }
    }

    file.close();
    return lines;
}