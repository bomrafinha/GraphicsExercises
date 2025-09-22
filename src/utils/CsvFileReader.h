#ifndef CSV_FILE_READER_H
#define CSV_FILE_READER_H

#include <string>
#include <vector>
#include <fstream> // Para std::ifstream

// Classe utilitária para ler um arquivo CSV linha por linha.
class CsvFileReader {
public:
    // Lê todas as linhas de um arquivo CSV e as retorna como um vetor de strings.
    static std::vector<std::string> readAllLines(const std::string& filePath);
};

#endif