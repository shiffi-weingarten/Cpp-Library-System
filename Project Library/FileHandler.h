#pragma once
#include <fstream>
#include <string>
#include <stdexcept>
#include <cstring>
using namespace std;

class FileHandler {
private:
    ofstream file;
    char* buffer;

public:
    // פתיחת קובץ
    FileHandler(const string& filename) : buffer(nullptr) {
        file.open(filename);
        if (!file.is_open())
            throw runtime_error("Failed to open file: " + filename);
    }

    // סגירה ושחרור
    ~FileHandler() {
        if (file.is_open())
            file.close();
        delete[] buffer;
    }

    // כתיבה לקובץ
    void write(const string& data) {
        if (!file.is_open())
            throw runtime_error("File is not open");
        file << data << "\n";
    }

    // הקצאת buffer חדש
    void setBuffer(const char* data) {
        delete[] buffer;
        buffer = new char[strlen(data) + 1];
        strcpy_s(buffer, strlen(data) + 1, data);
    }
};
