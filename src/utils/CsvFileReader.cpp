#include "CsvFileReader.h"
#include <iostream> // Para mensagens de erro (opcional)

std::vector<std::string> CsvFileReader::readAllLines(const std::string& filePath) {
    std::vector<std::string> lines;
    std::ifstream file(filePath); // Abre o arquivo

    if (!file.is_open()) {
        std::cerr << "Erro: Nao foi possivel abrir o arquivo CSV: " << filePath << std::endl;
        return lines; // Retorna vetor vazio se o arquivo não puder ser aberto
    }

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) { // Ignora linhas vazias
            lines.push_back(line);
        }
    }

    file.close();
    return lines;
}