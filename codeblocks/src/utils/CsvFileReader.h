#ifndef CSV_FILE_READER_H
#define CSV_FILE_READER_H

#include <string>
#include <vector>
#include <fstream>

class CsvFileReader {
public:
    static std::vector<std::string> readAllLines(const std::string& filePath);
};

#endif
